"""targets.py: objdiff target objects and objdiff.json for the progress report.

objdiff compares each unit's compiled C (the base object) with a target object that
holds the original functions. The targets are generated at build time from the
contributor's own orig/us/code.bin and never committed:

  - each function gets its own section, i.<name>, as armcc's --split_sections gives,
    and a symbol sized like armcc's (code without the trailing literal pool); its literal-pool words
    and the string literals an ADR points at are data words, as in armcc's object;
  - a B/BL/BLX to another function's entry becomes a relocation to that function's
    name, and a literal-pool word that points into the image becomes a relocation to
    its name (symbols/functions.csv, symbols/data.csv, else FUN_/DAT_<address>), so
    the target relocates like armcc's output does;
  - everything else is the original word.

Units: one per source file in src/ (target: the original of every function that file
defines), and one per 64 KB of .text and progress category for every function no C file
defines yet (target only, so it counts as unmatched): asm/text_<start> for the game,
asm/runtime/ and asm/sdk/ for the functions config/us/progress_categories.csv puts in
the runtime library or the SDK (tools/progress_categories.py). Padding and data pieces (config/us/functions.csv
kind) are left out, so they count neither way.
"""

import csv
import json
import os
from concurrent.futures import ThreadPoolExecutor

import arm_scan

CONDS = ["eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le", "", ""]
RANGE = 0x10000
# tools/progress_categories.py: the game's own code, and what is not Grezzo's
CATEGORIES = [
    {"id": "game", "name": "Game"},
    {"id": "runtime", "name": "ARM runtime library"},
    {"id": "sdk", "name": "Nintendo SDK"},
]
IMAGE_END = 0x7D0000  # past .bss's end
NOP = 0xE1A00000  # mov r0, r0


class Targets:
    def __init__(self, root, version, code, base, functions, names, data_names, categories=None):
        self.root = root
        # address -> "runtime" or "sdk" (config/us/progress_categories.csv); the rest is game
        self.categories = categories or {}
        self.version = version
        self.code = code
        self.base = base
        self.rows = functions  # address -> dict(size, code, thumb, kind)
        self.name_at = {}
        for name, addr in names.items():
            # a C++ function is listed by name and mangled name: the target uses the symbol
            # the compiled C has, the mangled one (tools/symbols.py)
            if addr not in self.name_at or name.startswith("_Z"):
                self.name_at[addr] = name
        self.data_at = {addr: name for name, addr in data_names.items()}
        # armlink's --inline: call address -> callee, where the image has the callee's one instruction in place of
        # the call (compile.py's linker_inline); the target has the call, as armcc's object does
        self.inlined_calls = {}
        self.entries = sorted(self.rows)

    def fname(self, addr):
        return self.name_at.get(addr, "FUN_%08x" % addr)

    def symbol_for_word(self, v):
        """Name a pointer word, or None if it is not an address we name."""
        if v & 1 and (v & ~1) in self.rows and self.rows[v & ~1]["thumb"]:
            return self.fname(v & ~1)
        if v in self.rows and self.rows[v]["kind"] == "func":
            return self.fname(v)
        if v in self.data_at:
            return self.data_at[v]
        if self.base + 0x51D000 <= v < IMAGE_END:  # .rodata, .data, .bss
            return "DAT_%08x" % v
        return None

    # ---- one function as assembly
    def function_asm(self, addr):
        r = self.rows[addr]
        name = self.fname(addr)
        size, csize = r["size"], r["code"]
        out = ['\t.section i.%s,"ax",%%progbits' % name, "\t.global %s" % name, "\t.type %s, %%function" % name]
        if r["thumb"] or addr & 3:
            out += ["\t.thumb", "\t.thumb_func", "%s:" % name]
            for off in range(0, size - size % 2, 2):
                h = self.code[addr - self.base + off] | (self.code[addr - self.base + off + 1] << 8)
                out.append("\t.inst.n 0x%04x" % h)
            out.append("\t.size %s, %d" % (name, size))
            return out
        out += ["\t.arm", "%s:" % name]
        pool = arm_scan.pool_words(self.code, self.base, addr, size)
        strings = arm_scan.string_words(self.code, self.base, addr, size)  # string literals an ADR points at
        pool |= strings | arm_scan.block_words(self.code, self.base, addr, size)  # a local array's initializer
        end = addr + size
        nxt = self.rows.get(end)
        if (
            csize >= size - 4
            and arm_scan.word(self.code, self.base, end - 4) == NOP
            and nxt
            and nxt["kind"] == "func"
            and not nxt["thumb"]
        ):
            # armlink's --branchnop: the object had `b <the next function>`, a tail call into it
            csize = size
            branch_nop = addr + size - 4
        else:
            branch_nop = None
        switch = None  # __switch$$, armcc's label after an ldr pc, [pc, rN, lsl #2]
        for k in range(size // 4):
            a = addr + 4 * k
            w = arm_scan.word(self.code, self.base, a)
            if 4 * k == csize:
                out.append("\t.size %s, %d" % (name, csize))
            if a == branch_nop:
                out.append("\tb %s" % self.fname(end))
                continue
            if a in self.inlined_calls:
                out.append("\tbl %s" % self.inlined_calls[a])
                continue
            if switch is not None and a == switch:
                out.append('\t.set "__switch$$", .')
            if switch is not None and a > switch and addr <= w < end and k < csize // 4:
                out.append('\t.word "__switch$$"+%d' % (w - switch))
                continue
            if (w & 0x0FFFFFF0) == 0x079FF100 and k not in pool:  # ldr<c> pc, [pc, rN, lsl #2]
                switch = a + 4
            if k in pool or 4 * k >= csize:
                # a string's bytes can look like an address ("n_l\0" is 0x006C5F6E); armcc's object has no relocation there
                sym = None if k in strings else self.symbol_for_word(w)
                out.append("\t.word %s" % sym if sym else "\t.word 0x%08x" % w)
                continue
            bt = arm_scan.branch_target(w, a)
            if bt:
                t, link, blx = bt
                outside = not (addr <= t < end) or (t == addr and link)
                if outside and blx and t in self.rows:
                    # a call into Thumb code: armcc's object has `bl`, which the link made a `blx` (compile.py)
                    out.append("\tbl %s" % self.fname(t))
                    continue
                # a named function is a call target even where the table has no entry for it (one that starts
                # inside a piece, after a tail branch --branchnop made a NOP: Collider_DestroyCylinder)
                named = t in self.name_at and t not in self.rows
                if outside and not blx and (named or (t in self.rows and self.rows[t]["kind"] == "func")):
                    cond = CONDS[w >> 28]
                    out.append("\t%s%s %s" % ("bl" if link else "b", cond, self.fname(t)))
                    continue
            out.append("\t.inst 0x%08x" % w)
        if csize >= size:
            out.append("\t.size %s, %d" % (name, csize))
        return out

    # ---- units
    def units(self, c_units):
        """c_units: [(unit name, source path, base object, [function addresses])]."""
        in_c = {a for _, _, _, addrs in c_units for a in addrs}
        units = [(name, src, base_obj, addrs) for name, src, base_obj, addrs in c_units]
        ranges = {}
        for a in self.entries:
            if self.rows[a]["kind"] != "func" or a in in_c:
                continue
            cat = self.categories.get(a, "game")
            ranges.setdefault((a & ~(RANGE - 1), cat), []).append(a)
        for start, cat in sorted(ranges, key=lambda k: (k[1] != "game", k[1], k[0])):
            prefix = "asm/" if cat == "game" else "asm/%s/" % cat
            units.append(("%stext_%06x" % (prefix, start), None, None, ranges[start, cat]))
        return units

    def unit_category(self, name, addrs=()):
        """The progress category of a unit: asm/<category>/... for the library and the SDK, and for a source file the
        category its functions share (nn::fs's file class in src/game/grezzo/class_0063ae28.cpp is the SDK's)."""
        parts = name.split("/")
        if parts[0] == "asm" and len(parts) == 3:
            return parts[1]
        cats = {self.categories.get(a, "game") for a in addrs}
        return cats.pop() if len(cats) == 1 else "game"

    def write(self, c_units, build_dir, assemble):
        """Write and assemble each unit's target; return objdiff.json's unit list. A target whose assembly text is
        the same as last time, with its object present, is left as it is; the rest are assembled in parallel."""
        out = []
        pending = []
        for name, src, base_obj, addrs in self.units(c_units):
            s_path = os.path.join(build_dir, "target", name + ".s")
            o_path = s_path[:-2] + ".o"
            os.makedirs(os.path.dirname(s_path), exist_ok=True)
            lines = [
                "@ Generated from orig/%s/code.bin by compile.py --setup. Never commit." % self.version,
                "\t.syntax unified",
            ]
            for a in addrs:
                lines += self.function_asm(a)
            text = "\n".join(lines) + "\n"
            try:
                with open(s_path) as f:
                    same = f.read() == text
            except OSError:
                same = False
            if not (same and os.path.exists(o_path)):
                if os.path.exists(o_path):
                    os.remove(o_path)
                with open(s_path, "w") as f:
                    f.write(text)
                pending.append((s_path, o_path))
            unit = {"name": name, "target_path": os.path.relpath(o_path, self.root)}
            if base_obj:
                unit["base_path"] = os.path.relpath(base_obj, self.root)
            meta = {"progress_categories": [self.unit_category(name, addrs)], "auto_generated": src is None}
            if src:
                meta["source_path"] = os.path.relpath(src, self.root)
            unit["metadata"] = meta
            out.append(unit)
        with ThreadPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) - 1)) as ex:
            list(ex.map(lambda so: assemble(*so), pending))
        return out


def objdiff_json(units):
    return {
        "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
        "custom_make": "python3",
        "custom_args": ["compile.py", "--setup"],
        "build_target": False,
        "build_base": True,
        "watch_patterns": ["*.c", "*.cpp", "*.h"],
        "units": units,
        "progress_categories": CATEGORIES,
    }


def load_functions(path):
    out = {}
    with open(path) as f:
        for r in csv.DictReader(f):
            out[int(r["address"], 16)] = dict(
                size=int(r["size"]), code=int(r["code"]), thumb=r["thumb"] == "1", kind=r["kind"]
            )
    return out


def dump(obj, path):
    with open(path, "w") as f:
        json.dump(obj, f, indent=2)
        f.write("\n")
