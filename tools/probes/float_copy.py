#!/usr/bin/env python3
"""float_copy.py: does any armcc 5.04 b82 option copy a float through integer registers, as the game does?

    tools/docker-build.sh python3 tools/probes/float_copy.py            the game, the build's flags, the sweep
    tools/docker-build.sh python3 tools/probes/float_copy.py --combos   also every pair and triple of the
                                                                        single options that changed the probe
    tools/docker-build.sh python3 tools/probes/float_copy.py --sites    only count the game's float copies
    tools/docker-build.sh python3 tools/probes/float_copy.py --split    per source file, the game's core-register
                                                                        and VFP float copies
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
import struct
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


def sites():
    """Count the game's float copies (tools/float_copies.py) in placed and unmatched functions, and the source files
    that have both a placed function and a function with a core-register float copy. A function's source file is
    its unit's for a placed function, and otherwise its counterpart's file (config/us/candidates.csv, a found
    counterpart) or a location string it loads (config/us/source_attribution.csv), compared by stem. Nothing
    from code.bin is printed."""
    import csv

    sys.path.insert(0, str(ROOT / "tools"))
    import float_copies

    img = open(ROOT / "orig" / "us" / "code.bin", "rb").read()
    rows = csv.DictReader(open(ROOT / "config" / "us" / "functions.csv"))
    fs = [(int(r["address"], 16), int(r["code"])) for r in rows if r["thumb"] == "0" and r["kind"] == "func"]
    ld = open(ROOT / "build" / "us" / "code.ld").read()
    units = {int(a, 16): o for a, o in re.findall(r"\.c_([0-9a-f]{8}) 0x[0-9a-f]+ : \{ (\S+)\(i\.", ld)}
    placed = set(units)
    vfp, core, actor, core_fns = [0, 0], [0, 0], [0, 0], set()
    for a, c in fs:
        n_core, n_vfp = float_copies.scan(img, a, c)
        n_actor = float_copies.actor_field_copies(struct.unpack_from("<%dI" % (c // 4), img, a - 0x100000))
        core[a in placed] += n_core
        vfp[a in placed] += n_vfp
        actor[a in placed] += n_actor
        if (n_core or n_actor) and a not in placed:
            core_fns.add(a)

    def stem(path):
        s = os.path.splitext(os.path.basename(path))[0]
        return s[2:] if s.startswith("z_") else s

    files = {}
    for r in csv.DictReader(open(ROOT / "config" / "us" / "candidates.csv")):
        if r["found"] == "1" and r["file"]:
            files.setdefault(int(r["address"], 16), set()).add(stem(r["file"]))
    for r in csv.DictReader(open(ROOT / "config" / "us" / "source_attribution.csv")):
        files.setdefault(int(r["function"], 16), set()).add(stem(r["file"]))
    placed_stems = {stem(o) for o in units.values()}
    site_stems = set().union(*(files.get(a, set()) for a in core_fns)) if core_fns else set()
    attributed = sum(1 for a in core_fns if a in files)
    both = sorted(placed_stems & site_stems)
    print("sites: %d ARM functions, %d placed from C" % (len(fs), len(placed)))
    print("  float fields copied through a core register (ldr/str): %d in unmatched, %d in placed" % tuple(core))
    print("  Actor f32 fields copied through a core register:       %d in unmatched, %d in placed" % tuple(actor))
    print("  pure float copies through VFP (vldr/vstr):             %d in unmatched, %d in placed" % tuple(vfp))
    print(
        "  functions with a core-register float copy: %d, %d of them with a source file (candidate or location string)"
        % (len(core_fns), attributed)
    )
    print(
        "  source files with both a placed function and a float-copy site: %d of %d with a placed function"
        % (len(both), len(placed_stems))
    )
    print("    " + " ".join(both))
    blocked = float_copies.blocked_functions(img, fs)
    for p in float_copies.PATTERNS:
        print(
            "  %-10s functions: %d unmatched, %d placed"
            % (
                p,
                sum(1 for a in blocked if p in blocked[a] and a not in placed),
                sum(1 for a in blocked if p in blocked[a] and a in placed),
            )
        )
    return 0


def split():
    """Per source file, the game's two ways of copying a float: functions with a core-register float copy
    (core-copy, as tools/float_copies.py finds it) and functions with a pure VFP copy (vldr/vstr, nothing reading
    the register first). A function's file is its unit's when placed, else its found counterpart's or a location
    string's (as --sites). Nothing is compiled and nothing from code.bin is printed."""
    import csv

    sys.path.insert(0, str(ROOT / "tools"))
    import float_copies

    img = open(ROOT / "orig" / "us" / "code.bin", "rb").read()
    rows = csv.DictReader(open(ROOT / "config" / "us" / "functions.csv"))
    fs = [(int(r["address"], 16), int(r["code"])) for r in rows if r["thumb"] == "0" and r["kind"] == "func"]
    ld = open(ROOT / "build" / "us" / "code.ld").read()
    units = {int(a, 16): o for a, o in re.findall(r"\.c_([0-9a-f]{8}) 0x[0-9a-f]+ : \{ (\S+)\(i\.", ld)}

    def stem(path):
        s = os.path.splitext(os.path.basename(path))[0]
        return s[2:] if s.startswith("z_") else s

    files = {a: {stem(o)} for a, o in units.items()}
    for r in csv.DictReader(open(ROOT / "config" / "us" / "candidates.csv")):
        a = int(r["address"], 16)
        if r["found"] == "1" and r["file"] and a not in units:
            files.setdefault(a, set()).add(stem(r["file"]))
    for r in csv.DictReader(open(ROOT / "config" / "us" / "source_attribution.csv")):
        a = int(r["function"], 16)
        if a not in units:
            files.setdefault(a, set()).add(stem(r["file"]))
    core, vfp = set(), set()
    for a, c in fs:
        n_core, n_vfp = float_copies.scan(img, a, c)
        n_actor = float_copies.actor_field_copies(struct.unpack_from("<%dI" % (c // 4), img, a - 0x100000))
        if n_core or n_actor:
            core.add(a)
        if n_vfp:
            vfp.add(a)
    one = {a: next(iter(f)) for a, f in files.items() if len(f) == 1}
    per = {}
    for a, f in one.items():
        k = per.setdefault(f, [0, 0, 0])
        k[0] += a in core and a not in vfp
        k[1] += a in vfp and a not in core
        k[2] += a in core and a in vfp
    kinds = {f: (k[0] > 0 or k[2] > 0, k[1] > 0 or k[2] > 0) for f, k in per.items()}
    print(
        "split: functions with a core-register float copy %d, with a pure VFP copy %d, with both %d"
        % (len(core), len(vfp), len(core & vfp))
    )
    print(
        "  attributed to one source file: %d core-copy, %d pure-VFP, %d both"
        % tuple(
            sum(1 for a in one if t(a))
            for t in (
                lambda a: a in core and a not in vfp,
                lambda a: a in vfp and a not in core,
                lambda a: a in core and a in vfp,
            )
        )
    )
    print("  source files with any float-copy function: %d" % sum(1 for f in kinds if any(kinds[f])))
    print("    only core-register copies:  %d" % sum(1 for f in kinds if kinds[f] == (True, False)))
    print("    only pure VFP copies:       %d" % sum(1 for f in kinds if kinds[f] == (False, True)))
    print("    both kinds:                 %d" % sum(1 for f in kinds if kinds[f] == (True, True)))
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
    ap.add_argument("--split", action="store_true", help="per source file, core-register vs VFP float copies")
    args = ap.parse_args()
    if args.split:
        return split()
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
