"""callgraph.py: who reaches each function in .text, and which functions only the libraries reach.

Shared by tools/runtime_library.py and tools/progress_categories.py.

    python3 tools/callgraph.py          # write config/us/call_graph.csv
    python3 tools/callgraph.py --check  # is it current?

config/us/call_graph.csv is the graph of direct calls, addresses only, for what runs without the game's code
(tools/site/views.py): each function that calls another, and the functions it calls, branches to or reaches
through a veneer. tools/progress.sh rewrites it. Exit codes: 0 pass, 1 stale, 77 no orig/us/code.bin.

A function's references are every way code or data gets to its entry:

  call       ARM BL/BLX, Thumb BL/BLX
  branch     an ARM B or a Thumb unconditional B to the entry of another function (a tail call)
  veneer     an ARM-to-Thumb veneer (add ip, pc, #n; bx ip) whose target it is
  address    code that takes its address: ARM add rD, pc, #imm; Thumb adr + adds #1, or
             ldr rD, =offset; add rD, pc
  pointer    a word holding its address (with the Thumb bit for Thumb): in a function's literal
             pool it counts as that function's reference; anywhere else (vtables, tables in
             .rodata and .data) it is a *data* reference, from no known function

closure() grows categories from seeds to a fixed point: a function joins when it is not in the
barrier (functions known to be the game's), has at least one reference, no data reference, and
every reference comes from a function already in a category. It joins `runtime` if it is Thumb (ARM's library is the only Thumb code) or a veneer
to it, or every reference is runtime, and `sdk` otherwise. So nothing the game reaches joins, and nothing only a
data table reaches.
"""

import collections
import csv
import os
import struct
import sys

import arm_scan

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x100000
CODE = os.path.join(ROOT, "orig", "us", "code.bin")
GRAPH = os.path.join(ROOT, "config", "us", "call_graph.csv")


def load_table():
    """[{address, size, code, thumb}] for every func piece of config/us/functions.csv."""
    with open(os.path.join(ROOT, "config", "us", "functions.csv")) as f:
        return [
            dict(address=int(r["address"], 16), size=int(r["size"]), code=int(r["code"]), thumb=r["thumb"] == "1")
            for r in csv.DictReader(f)
            if r["kind"] == "func"
        ]


def _arm_targets(code, a, size):
    """(kind, target) for an ARM function's calls, branches, veneers and address-takes."""
    pool = arm_scan.pool_words(code, BASE, a, size)
    out = []
    for k in range(size // 4):
        if k in pool:
            continue
        x = a + 4 * k
        w = arm_scan.word(code, BASE, x)
        bt = arm_scan.branch_target(w, x)
        if bt:
            out.append(("call" if bt[1] else "branch", bt[0]))
        if (w & 0x0FFF0000) == 0x028F0000 and ((w >> 12) & 0xF) != 15:  # add rD, pc, #imm
            rot = ((w >> 8) & 0xF) * 2
            imm = w & 0xFF
            imm = ((imm >> rot) | (imm << (32 - rot))) & 0xFFFFFFFF if rot else imm
            v = (x + 8 + imm) & 0xFFFFFFFF
            if (w & 0xFFFFF000) == 0xE28FC000 and k + 1 < size // 4 and arm_scan.word(code, BASE, x + 4) == 0xE12FFF1C:
                out.append(("veneer", v & ~1))
            else:
                out.append(("address", v & ~1))
    return out


def _thumb_targets(code, a, size):
    out = [("call", t) for t in arm_scan.thumb_calls(code, BASE, a, size)]
    out += [("address", t) for t in arm_scan.thumb_adr_targets(code, BASE, a, size)]
    for x in range(a, a + size - 1, 2):
        h = arm_scan.half(code, BASE, x)
        if 0xE000 <= h < 0xE800:  # b (unconditional, +-2 KB)
            off = (h & 0x7FF) << 1
            if off & 0x800:
                off -= 0x1000
            out.append(("branch", x + 4 + off))
    return out


def references(code, table):
    """(refs, data): refs[f] = {(source function, kind)}; data[f] = words outside any function."""
    entries = {r["address"]: r for r in table}
    starts = sorted(entries)
    refs = collections.defaultdict(set)
    for r in table:
        a, s = r["address"], r["size"]
        for kind, t in (_thumb_targets if r["thumb"] else _arm_targets)(code, a, s):
            if t in entries and not (a <= t < a + s and t != a):
                if t == a and kind == "branch":
                    continue  # a loop back to its own start
                refs[t].add((a, kind))
    want = {}
    for a, r in entries.items():
        want[a | 1 if r["thumb"] else a] = a
    data = collections.defaultdict(int)
    import bisect

    for off in range(0, len(code) - 3, 4):
        (w,) = struct.unpack_from("<I", code, off)
        t = want.get(w)
        if t is None:
            continue
        at = BASE + off
        i = bisect.bisect_right(starts, at) - 1
        if i >= 0 and at < starts[i] + entries[starts[i]]["size"]:
            refs[t].add((starts[i], "pointer"))
        else:
            data[t] += 1
    return refs, data


def merged_pieces(code, table):
    """ARM pieces that probably hold more than one function: code follows a literal pool that no
    branch in the piece reaches (the function table's ARM splitter misses a function that starts
    after its neighbour's pool without a push). Their references are not trusted to extend a
    category: they may come from the neighbour."""
    out = set()
    for r in table:
        a, size = r["address"], r["size"]
        if r["thumb"] or a & 3:
            continue
        n = size // 4
        pool = arm_scan.pool_words(code, BASE, a, size)
        ws = [arm_scan.word(code, BASE, a + 4 * i) for i in range(n)]
        targets = set()
        for i, w in enumerate(ws):
            if i in pool:
                continue
            bt = arm_scan.branch_target(w, a + 4 * i)
            if bt and a <= bt[0] < a + size:
                targets.add(bt[0])
            if (w & 0x0FFFFFF0) == 0x079FF100:  # a jump table: its cases are not branches
                targets = None
                break
        if targets is None:
            continue
        for i in range(1, n):
            if (i - 1) in pool and i not in pool and ws[i] not in (0, 0xE1A00000) and (ws[i] >> 28) == 0xE:
                if a + 4 * i not in targets:
                    out.add(a)
                    break
    return out


def veneers(code, table):
    """ARM pieces that are only an ARM-to-Thumb veneer (add ip, pc, #n; bx ip, maybe after a NOP;
    or ldr pc, [pc, #-4] and the target): the linker's glue for calling the Thumb library."""
    out = set()
    for r in table:
        a, n = r["address"], r["size"] // 4
        if r["thumb"] or a & 3:
            continue
        if n == 2 and arm_scan.word(code, BASE, a) == 0xE51FF004 and arm_scan.word(code, BASE, a + 4) & 1:
            out.add(a)  # long veneer: ldr pc, [pc, #-4]; .word target+1
            continue
        if not 2 <= n <= 3:
            continue
        ws = [arm_scan.word(code, BASE, a + 4 * i) for i in range(n)]
        if ws[0] == 0xE1A00000:
            ws = ws[1:]
        if len(ws) == 2 and arm_scan.veneer_target(ws[0], ws[1], 0) is not None:
            out.add(a)
    return out


def closure(table, refs, data, seeds, barrier=(), untrusted=(), glue=()):
    """address -> category: the seeds, then every function only the categorised ones reach.
    A function in `barrier` (known game code) never joins, so nothing reached through it does.
    A reference from an `untrusted` piece (merged_pieces) never counts as categorised. A `glue`
    piece (veneers) joins `runtime`, like Thumb code, whoever reaches it."""
    cats = dict(seeds)
    thumb = {r["address"]: r["thumb"] for r in table}
    thumb.update({a: True for a in glue})
    barrier = set(barrier)
    untrusted = set(untrusted)
    changed = True
    while changed:
        changed = False
        for r in table:
            f = r["address"]
            if f in cats or f in barrier or data.get(f):
                continue
            srcs = {s for s, _k in refs.get(f, ())} - {f}
            if not srcs or not all(s in cats and s not in untrusted for s in srcs):
                continue
            cats[f] = "runtime" if thumb[f] or all(cats[s] == "runtime" for s in srcs) else "sdk"
            changed = True
    return cats


def direct_calls(refs):
    """{function: the functions it calls, branches to or reaches through a veneer}, from references()."""
    calls = collections.defaultdict(set)
    for target, sources in refs.items():
        for source, kind in sources:
            if kind in ("call", "branch", "veneer") and source != target:
                calls[source].add(target)
    return calls


def render(calls):
    rows = ["%08x,%s" % (a, " ".join("%08x" % t for t in sorted(calls[a]))) for a in sorted(calls)]
    return "\n".join(["address,calls"] + rows) + "\n"


def load_calls(path=GRAPH):
    """{function: [functions it calls]} from config/us/call_graph.csv."""
    with open(path) as f:
        return {int(r["address"], 16): [int(t, 16) for t in r["calls"].split()] for r in csv.DictReader(f)}


def main(argv):
    if not os.path.exists(CODE):
        print("callgraph: no orig/us/code.bin")
        return 77
    with open(CODE, "rb") as f:
        refs, _data = references(f.read(), load_table())
    text = render(direct_calls(refs))
    old = None
    if os.path.exists(GRAPH):
        with open(GRAPH) as f:
            old = f.read()
    if "--check" in argv:
        if text != old:
            print("callgraph: config/us/call_graph.csv is stale; run python3 tools/callgraph.py")
            return 1
    elif text != old:
        with open(GRAPH, "w") as f:
            f.write(text)
    print("callgraph: %d functions make direct calls" % (text.count("\n") - 1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
