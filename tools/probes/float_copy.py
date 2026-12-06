#!/usr/bin/env python3
"""float_copy.py: does any armcc 5.04 b82 option copy a float through integer registers, as the game does?

    tools/docker-build.sh python3 tools/probes/float_copy.py            the game, the build's flags, the sweep
    tools/docker-build.sh python3 tools/probes/float_copy.py --combos   also every pair and triple of the
                                                                        single options that changed the probe
    tools/docker-build.sh python3 tools/probes/float_copy.py --sites    only count the game's float copies
    tools/docker-build.sh python3 tools/probes/float_copy.py --builds   the probe under every armcc build in
                                                                        tools_cache/armcc, with the build's flags

tools/probes/float_copy.cpp has three functions over an Actor-like layout. Each is classified by how it loads the
source field: `int` (ldr), `vfp` (vldr), `ldm`, or `mixed`. The game's own code for the same work is classified
the same way from your code.bin (nothing from it is printed but the instruction kinds):

    copy_field     scale.x (+0x58) copied to scale.z and scale.y      EnWallmas_Die       0x555048
    copy_to_stack  pos (+0x24..+0x2C) copied to a stack Vec3f        EnHitTag_WaitForHit 0x58BF84
    control_arith  scale.x copied and used in arithmetic             0x4AEF04

The sweep starts from compile.py's flags and changes one option family at a time: every --fpmode, every --fpu
armcc lists, every --cpu it lists, -O0 to -O3 with -Otime and -Ospace, and the documented options that touch
float code or load/store selection. A variant the compiler rejects is reported as such. A variant matches the
game when it gives int, int, vfp.
"""

import argparse
import itertools
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT))
import compile as build  # noqa: E402

PROBE = ROOT / "tools" / "probes" / "float_copy.cpp"
FUNCS = {
    # name: (game address, source offsets)
    "copy_field": (0x555048, {0x58}),
    "copy_to_stack": (0x58BF84, {0x24, 0x28, 0x2C}),
    "control_arith": (0x4AEF04, {0x58}),
}
GAME_WANTS = ("int", "int", "vfp")
LOAD = re.compile(r"^\s*(?:[0-9a-f]+:\s+[0-9a-f]+\s+)?(v?ldr|ldm)\S*\s+(\S+), \[?(r\d+)(?:, #(-?\d+))?")

FPMODES = ["ieee_full", "ieee_fixed", "ieee_no_fenv", "std", "fast"]
FPUS = [
    "VFPv2",
    "VFPv3",
    "VFPv3_FP16",
    "VFPv3_D16",
    "VFPv3_D16_FP16",
    "VFPv4",
    "VFPv4_D16",
    "FPv4-SP",
    "SoftVFP",
    "SoftVFP+VFPv2",
    "SoftVFP+VFPv3",
    "SoftVFP+VFPv3_FP16",
    "SoftVFP+VFPv3_D16",
    "SoftVFP+VFPv3_D16_FP16",
    "SoftVFP+VFPv4",
    "SoftVFP+VFPv4_D16",
    "SoftVFP+FPv4-SP",
    "None",
]
OPT_LEVELS = [[o, t] for o in ("-O0", "-O1", "-O2", "-O3") for t in ("-Otime", "-Ospace")]
# armcc 5.04's documented options that bear on float code generation or on load/store selection
OTHERS = [
    ["--apcs=/hardfp"],
    ["--apcs=/softfp"],
    ["--unaligned_access"],
    ["--no_unaligned_access"],
    ["--split_ldm"],
    ["--retain=paths"],
    ["--retain=calls"],
    ["--retain=fns"],
    ["--memaccess=-UL41"],
    ["--vectorize"],
    ["--no_vectorize"],
    ["--no_inline"],
    ["--no_autoinline"],
    ["--autoinline"],
    ["--no_data_reorder"],
    ["--reduce_paths"],
    ["--no_reduce_paths"],
    ["--multiply_latency=1"],
    ["--fp16_format=ieee"],
    ["--library_interface=aeabi_clib"],
    ["--library_interface=rvct40"],
    ["--no_restrict"],
    ["--restrict"],
    ["--strict"],
    ["--no_multifile"],
    ["--multifile"],
    ["--loose_implicit_cast"],
    ["--no_hide_all"],
    ["--enum_is_int"],
    ["--no_vfe"],
    ["-forceinline"],
    ["--c90"],
    ["--c99"],
]
FAMILIES = {
    "--fpmode": lambda f: f.startswith("--fpmode="),
    "--fpu": lambda f: f.startswith("--fpu="),
    "--cpu": lambda f: f.startswith("--cpu="),
    "-O": lambda f: f in ("-O0", "-O1", "-O2", "-O3", "-Otime", "-Ospace"),
}


def cpus():
    r = subprocess.run(["wibo", str(build.ARMCC), "--cpu", "list"], capture_output=True, text=True)
    return re.findall(r"--cpu=(\S+)", r.stdout + r.stderr)


def with_flags(change):
    """compile.py's flags with each option family in `change` replaced by its new value."""
    flags = list(build.CFLAGS)
    for f in change:
        fam = next((k for k, test in FAMILIES.items() if test(f)), None)
        if fam:
            flags = [g for g in flags if not FAMILIES[fam](g)]
        if f == "--no_vfe":
            flags = [g for g in flags if g != "--vfe"]
        if f == "-forceinline":  # the build without --forceinline
            flags = [g for g in flags if g != "--forceinline"]
        if f == "--no_data_reorder":
            flags = [g for g in flags if g != "--data-reorder"]
        if f in ("--c90", "--c99"):
            flags = [g for g in flags if g != "--cpp"]
    if any(FAMILIES["-O"](f) for f in change):
        flags += [f for f in change if FAMILIES["-O"](f)]
        change = [f for f in change if not FAMILIES["-O"](f)]
    return flags + [f for f in change if f != "-forceinline"]


def classify(lines, offsets):
    kinds = set()
    for line in lines:
        m = LOAD.match(line)
        if not m:
            continue
        op, _dst, _base, off = m.groups()
        if op == "ldm":
            kinds.add("ldm")
        elif off is not None and int(off) in offsets:
            kinds.add("vfp" if op == "vldr" else "int")
    if not kinds:
        return "none"
    return kinds.pop() if len(kinds) == 1 else "mixed"


def disassemble_object(obj):
    out = subprocess.run(["arm-none-eabi-objdump", "-d", obj], capture_output=True, text=True).stdout
    funcs, cur = {}, None
    for line in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(\w+)>:", line)
        if m:
            cur = m.group(1)
            funcs[cur] = []
        elif cur and "\t" in line:
            funcs[cur].append(line.split("\t", 2)[-1] if line.count("\t") >= 2 else line)
    return funcs


def game_kinds():
    code = ROOT / "orig" / "us" / "code.bin"
    if not code.exists():
        return None
    sizes = {}
    for line in open(ROOT / "config" / "us" / "functions.csv"):
        p = line.split(",")
        if p[0] != "address":
            sizes[int(p[0], 16)] = int(p[1])
    out = []
    for addr, offsets in FUNCS.values():
        dis = subprocess.run(
            [
                "arm-none-eabi-objdump",
                "-D",
                "-b",
                "binary",
                "-marm",
                "--adjust-vma=0x100000",
                "--start-address=%d" % addr,
                "--stop-address=%d" % (addr + sizes[addr]),
                str(code),
            ],
            capture_output=True,
            text=True,
        ).stdout
        lines = [x.split("\t", 2)[-1] for x in dis.splitlines() if x.count("\t") >= 2]
        out.append(classify(lines, offsets))
    return tuple(out)


def probe(change, tmp, armcc=None):
    obj = os.path.join(tmp, "p_%d_%d.o" % (abs(hash(tuple(change))), abs(hash(str(armcc)))))
    src = os.path.join(tmp, "float_copy.cpp")
    r = subprocess.run(
        ["wibo", str(armcc or build.ARMCC), "-c", *with_flags(change), src, "-o", obj], capture_output=True, text=True
    )
    if r.returncode != 0 or not os.path.exists(obj):
        err = (r.stdout + r.stderr).strip().splitlines()
        return change, None, (err[0] if err else "rejected")[:90], None
    funcs = disassemble_object(obj)
    kinds = tuple(classify(funcs.get(n, []), offs) for n, (_a, offs) in FUNCS.items())
    text = tuple("\n".join(funcs.get(n, [])) for n in FUNCS)
    return change, kinds, None, text


def _sreg(w, pos):
    """A single-precision register field: Vd (bits 12, 22), Vn (16, 7) or Vm (0, 5)."""
    return ((w >> pos) & 15) * 2 + ((w >> {12: 22, 16: 7, 0: 5}[pos]) & 1)


def _vldst(w):
    """('l' or 's', Sd) for a VLDR/VSTR of a single register off a base register, else None."""
    if (w >> 24) & 0xF == 0xD and (w >> 8) & 0xF == 0xA and not (w >> 21) & 1 and (w >> 16) & 15 != 15:
        return ("l" if (w >> 20) & 1 else "s"), _sreg(w, 12)
    return None


def _vreads(w):
    if (w >> 24) & 0xF == 0xE and (w >> 8) & 0xF == 0xA:
        if (w >> 4) & 1:  # VMOV core <- single reads Vn
            return {_sreg(w, 16)} if (w >> 20) & 1 and (w >> 21) & 7 == 0 else set()
        return {_sreg(w, 16), _sreg(w, 0)}
    return set()


def _vwrites(w):
    if (w >> 24) & 0xF == 0xE and (w >> 8) & 0xF == 0xA:
        if not (w >> 4) & 1:
            return {_sreg(w, 12)}
        if not (w >> 20) & 1 and (w >> 21) & 7 == 0:
            return {_sreg(w, 16)}
    return set()


def _ldst(w):
    """('l' or 's', Rd) for an LDR/STR word with an immediate offset off a base register (not pc), else None."""
    if (w >> 26) & 3 == 1 and not (w >> 25) & 1 and (w >> 24) & 1 and not (w >> 22) & 1 and not (w >> 21) & 1:
        if (w >> 16) & 15 != 15:
            return ("l" if (w >> 20) & 1 else "s"), (w >> 12) & 15
    return None


def sites():
    """Count, over every ARM function of code.bin, (a) copies of a field through a core register (LDR then STR of
    that register) where the same function also reads that field with VLDR, so the field is a float; (b) pure
    float copies, VLDR then VSTR of the register with no VFP instruction reading it before it is reloaded. Each
    split into functions the build places from C and the rest. Nothing from code.bin is printed."""
    import csv
    import struct

    img = open(ROOT / "orig" / "us" / "code.bin", "rb").read()
    rows = csv.DictReader(open(ROOT / "config" / "us" / "functions.csv"))
    fs = [(int(r["address"], 16), int(r["code"])) for r in rows if r["thumb"] == "0" and r["kind"] == "func"]
    ld = open(ROOT / "build" / "us" / "code.ld").read()
    placed = {int(m, 16) for m in re.findall(r"\.c_([0-9a-f]{8}) 0x[0-9a-f]+ : \{ \S+\(i\.", ld)}
    vfp, core = [0, 0], [0, 0]
    for a, c in fs:
        ws = struct.unpack_from("<%dI" % (c // 4), img, a - 0x100000)
        vloads = {((v >> 16) & 15, (v & 0xFF) * 4) for v in ws if (_vldst(v) or ("",))[0] == "l" and (v >> 23) & 1}
        for i, w in enumerate(ws):
            x = _vldst(w)
            if x and x[0] == "l":
                n, stored = x[1], False
                for v in ws[i + 1 : i + 10]:
                    y = _vldst(v)
                    if y and y[0] == "s" and y[1] == n:
                        stored = True
                        continue
                    if n in _vreads(v):
                        stored = False
                        break
                    if (y and y[1] == n) or n in _vwrites(v) or (v >> 25) & 7 == 5:
                        break
                vfp[a in placed] += stored
            x = _ldst(w)
            if x and x[0] == "l" and (w >> 23) & 1 and ((w >> 16) & 15, w & 0xFFF) in vloads:
                for v in ws[i + 1 : i + 10]:
                    y = _ldst(v)
                    if y and y[0] == "s" and y[1] == x[1]:
                        core[a in placed] += 1
                        break
                    if (v >> 25) & 7 == 5:
                        break
    print("sites: %d ARM functions, %d placed from C" % (len(fs), len(placed)))
    print("  float fields copied through a core register (ldr/str): %d in unmatched, %d in placed" % tuple(core))
    print("  pure float copies through VFP (vldr/vstr):             %d in unmatched, %d in placed" % tuple(vfp))
    return 0


def builds():
    found = sorted((ROOT / "tools_cache" / "armcc").glob("*/*/bin/armcc.exe"))
    with tempfile.TemporaryDirectory() as tmp:
        with open(PROBE) as f, open(os.path.join(tmp, "float_copy.cpp"), "w") as g:
            g.write(f.read())
        with ThreadPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) - 1)) as ex:
            res = list(ex.map(lambda b: probe([], tmp, b), found))
    game = game_kinds()
    print("game (code.bin): %s" % (" ".join(game) if game else "skipped, no orig/us/code.bin"))
    n = 0
    for b, (_c, kinds, err, _t) in zip(found, res):
        label = "/".join(b.relative_to(ROOT / "tools_cache" / "armcc").parts[:2])
        print("  %-10s %s" % (label, " ".join(kinds) if kinds else "rejected: " + err))
        n += kinds == GAME_WANTS
    print("float_copy --builds: %d of %d builds give the game's int, int, vfp" % (n, len(found)))
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--combos", action="store_true", help="also pairs and triples of the options that changed it")
    ap.add_argument("--builds", action="store_true", help="the probe under every armcc build in tools_cache/armcc")
    ap.add_argument("--sites", action="store_true", help="only count the game's float copies (needs the build)")
    args = ap.parse_args()
    if args.sites:
        return sites()
    if args.builds:
        return builds()

    game = game_kinds()
    print("game (code.bin):          %s" % (" ".join(game) if game else "skipped, no orig/us/code.bin"))
    print("wanted:                   %s  (copy_field copy_to_stack control_arith)" % " ".join(GAME_WANTS))

    singles = [["--fpmode=" + m] for m in FPMODES] + [["--fpu=" + f] for f in FPUS]
    singles += [["--cpu=" + c] for c in cpus()] + OPT_LEVELS + OTHERS
    with tempfile.TemporaryDirectory() as tmp:
        src = os.path.join(tmp, "float_copy.cpp")
        with open(PROBE) as f, open(src, "w") as g:
            g.write(f.read())
        jobs = max(1, (os.cpu_count() or 2) - 1)
        with ThreadPoolExecutor(max_workers=jobs) as ex:
            _c, base_kinds, _e, base_text = probe([], tmp)
            print("build flags:              %s" % " ".join(base_kinds))
            results = list(ex.map(lambda c: probe(c, tmp), singles))
        rejected = [(c, e) for c, k, e, _t in results if k is None]
        accepted = [(c, k, t) for c, k, e, t in results if k is not None]
        changed = [(c, k) for c, k, t in accepted if t != base_text]
        # one option per distinct output of the probe: two options that give the same code combine the same way
        distinct = {}
        for c, _k, t in accepted:
            if t != base_text:
                distinct.setdefault(t, c)
        matches = [c for c, k, _t in accepted if k == GAME_WANTS]
        print(
            "\nsingle options: %d tried, %d accepted, %d rejected, %d change the probe's code"
            % (len(singles), len(accepted), len(rejected), len(changed))
        )
        for c, k in changed:
            print("  changes  %-34s %s" % (" ".join(c), " ".join(k)))
        for c, e in rejected:
            print("  rejected %-34s %s" % (" ".join(c), e))
        kinds = {}
        for c, k, _t in accepted:
            kinds.setdefault(k, []).append(" ".join(c))
        print("\nload kinds over accepted single options:")
        for k, cs in sorted(kinds.items(), key=lambda x: -len(x[1])):
            print("  %-16s %3d options" % (" ".join(k), len(cs)))
        combos_tried = 0
        if args.combos:
            # one option per distinct changed output, at most one per family, in pairs and triples
            pool = list(distinct.values())
            print(
                "\n%d distinct outputs among the changing options: %s"
                % (len(pool), ", ".join(" ".join(c) for c in pool))
            )
            combos = []
            for n in (2, 3):
                for group in itertools.combinations(pool, n):
                    fams = [next((k for k, t in FAMILIES.items() if t(g[0])), g[0]) for g in group]
                    if len(set(fams)) == n:
                        combos.append([f for g in group for f in g])
            with ThreadPoolExecutor(max_workers=jobs) as ex:
                cres = list(ex.map(lambda c: probe(c, tmp), combos))
            combos_tried = len(combos)
            ok = [c for c, k, e, _t in cres if k is not None]
            cm = [c for c, k, e, _t in cres if k == GAME_WANTS]
            ckinds = {}
            for _c, k, _e, _t in cres:
                if k is not None:
                    ckinds.setdefault(k, 0)
                    ckinds[k] += 1
            print("\ncombinations: %d tried (pairs and triples), %d accepted" % (combos_tried, len(ok)))
            for k, n in sorted(ckinds.items(), key=lambda x: -x[1]):
                print("  %-16s %3d combinations" % (" ".join(k), n))
            matches += cm
    print()
    if matches:
        for c in matches:
            print("MATCHES THE GAME: %s" % " ".join(c))
    print("float_copy: %d of %d variants give the game's int, int, vfp" % (len(matches), len(singles) + combos_tried))
    return 0


if __name__ == "__main__":
    sys.exit(main())
