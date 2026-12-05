#!/usr/bin/env python3
"""version_map.py: map USA 1.0 addresses to USA 1.1 addresses.

Inputs (all regenerated locally, none committed):
  scratch/v10/code.bin, scratch/v11/code.bin        from tools/extract_code.py
  build/decomp/v10_functions.csv, v11_functions.csv from tools/ghidra/ExportFunctions.java

How functions are paired:
  1. exact: the function's instructions are identical once branch targets (B/BL/BLX
     immediates) are masked. Pairs must be unique on both sides.
  2. order: between two exact pairs, the unpaired functions on each side are paired in
     order when both sides have the same count. Their sizes are compared and the
     instructions scored, which sets the confidence.
How data is paired:
  Each paired function's PC-relative literal loads are followed to their pool words. A
  word that is an address outside .text on both sides gives a (1.0, 1.1) data pair.
  Pairs are voted on, then a piecewise offset table covers addresses between them.

Outputs:
  symbols/version_map.csv  kind,v10,v11,size10,size11,method,score
  build/decomp/version_map_report.txt  counts and the functions 1.1 changed

Usage: python3 tools/version_map.py              build both outputs
       python3 tools/version_map.py 0x1f6524 ...  print the 1.1 address of each 1.0 address
The module can also be imported: VersionMap(...).to_v11(addr) converts one address.
"""

import bisect
import collections
import csv
import difflib
import hashlib
import os
import struct
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x100000
MAX_ALIGN = 0x10000  # longest piece aligned (bytes); longer ones are left to the data pairs


def load_code(path):
    with open(path, "rb") as f:
        return f.read()


def load_exheader(path):
    with open(path, "rb") as f:
        e = f.read(0x40)
    text = struct.unpack_from("<III", e, 0x10)
    ro = struct.unpack_from("<III", e, 0x20)
    data = struct.unpack_from("<III", e, 0x30)
    bss = struct.unpack_from("<I", e, 0x3C)[0]
    text_end = text[0] + text[1] * 0x1000
    data_end = data[0] + data[1] * 0x1000
    return dict(
        text=(text[0], text_end),
        ro=(ro[0], ro[0] + ro[1] * 0x1000),
        data=(data[0], data_end),
        bss=(data_end, data_end + bss),
    )


def load_functions(path):
    out = []
    with open(path) as f:
        for row in csv.DictReader(f):
            entry = int(row["entry"], 16)
            size = int(row["size"])
            lo, hi = int(row["min"], 16), int(row["max"], 16)
            contiguous = lo == entry and hi - lo + 1 == size
            # compare the contiguous piece that starts at the entry (bodies can include pieces
            # elsewhere: code the compiler shares, or a range split by a literal pool)
            first = int(row.get("first") or 0) or (size if contiguous else 0)
            out.append(
                dict(
                    entry=entry,
                    size=size,
                    span=first,
                    contiguous=first > 0,
                    thumb=row["thumb"] == "1",
                    name=row["name"],
                )
            )
    out.sort(key=lambda r: r["entry"])
    return out


def words(code, addr, size):
    off = addr - BASE
    n = size // 4
    return struct.unpack_from("<%dI" % n, code, off)


def is_branch_imm(w):
    # ARM B/BL (cond != 1111) and BLX imm (cond == 1111): bits 27..25 == 101
    return (w >> 25) & 7 == 0b101


def normalize(ws):
    """Mask branch offsets, and pool words that are addresses into the image (they move)."""
    out = []
    for w in ws:
        if 0x100000 <= w < 0x800000:
            out.append(0)
        elif is_branch_imm(w):
            out.append(w & 0xFF000000)
        else:
            out.append(w)
    return tuple(out)


def halfwords(code, addr, size):
    off = addr - BASE
    return struct.unpack_from("<%dH" % (size // 2), code, off)


def normalize_thumb(hs):
    """Thumb: mask the offsets of BL/BLX pairs and of B / B<cond>."""
    out, i = [], 0
    while i < len(hs):
        h = hs[i]
        if 0xF000 <= h <= 0xF7FF and i + 1 < len(hs) and hs[i + 1] >= 0xE800:
            out += [0xF000, hs[i + 1] & 0xF800]
            i += 2
            continue
        if 0xE000 <= h <= 0xE7FF:
            h = 0xE000
        elif 0xD000 <= h <= 0xDDFF:
            h &= 0xFF00
        out.append(h)
        i += 1
    return tuple(out)


def ldr_literal_targets(addr, ws):
    """Yield (pool_address) for each LDR rX,[pc,#imm] in the function."""
    for i, w in enumerate(ws):
        # LDR (literal): cond 01 0 1 U 0 0 1 1111 Rt imm12  -> mask 0x0F7F0000 == 0x051F0000
        if (w & 0x0F7F0000) == 0x051F0000 and (w >> 28) != 0xF:
            imm = w & 0xFFF
            pc = addr + i * 4 + 8
            yield pc + imm if w & (1 << 23) else pc - imm


def score(a, b):
    """Fraction of equal normalized words, aligned from the start."""
    n = max(len(a), len(b))
    if n == 0:
        return 1.0
    same = sum(1 for x, y in zip(a, b) if x == y)
    return same / n


class VersionMap:
    def __init__(self, v10, v11):
        self.v10, self.v11 = v10, v11
        self.code = {k: load_code(os.path.join(REPO, "scratch", k, "code.bin")) for k in ("v10", "v11")}
        self.seg = {k: load_exheader(os.path.join(REPO, "scratch", k, "exheader.bin")) for k in ("v10", "v11")}
        self.funcs = {"v10": v10, "v11": v11}
        self.pairs = []  # (f10, f11, method, score)
        self.data_pairs = {}  # v10 addr -> v11 addr
        self._build()

    def _sig(self, k, f):
        if not f["contiguous"]:
            return None
        n = f["span"]
        if f["thumb"] or f["entry"] & 2 or n % 4:
            return normalize_thumb(halfwords(self.code[k], f["entry"], n - n % 2))
        return normalize(words(self.code[k], f["entry"], n))

    def _build(self):
        sig = {k: [self._sig(k, f) for f in self.funcs[k]] for k in ("v10", "v11")}
        hashes = {}
        for k in ("v10", "v11"):
            h = collections.defaultdict(list)
            for i, s in enumerate(sig[k]):
                if s is not None and len(s) >= 2:
                    h[hashlib.sha1(repr(s).encode()).digest()].append(i)
            hashes[k] = h
        exact = []
        for h, i10 in hashes["v10"].items():
            i11 = hashes["v11"].get(h)
            if i11 and len(i10) == 1 and len(i11) == 1:
                exact.append((i10[0], i11[0]))
        exact.sort()
        # keep only pairs that are increasing on both sides (longest increasing subsequence)
        anchors = self._lis(exact)
        paired10, paired11 = set(), set()
        for i10, i11 in anchors:
            self.pairs.append((self.funcs["v10"][i10], self.funcs["v11"][i11], "exact", 1.0))
            paired10.add(i10)
            paired11.add(i11)
        # order pairing inside gaps
        bounds = [(-1, -1)] + anchors + [(len(self.funcs["v10"]), len(self.funcs["v11"]))]
        for (a10, a11), (b10, b11) in zip(bounds, bounds[1:]):
            g10 = [i for i in range(a10 + 1, b10) if i not in paired10]
            g11 = [i for i in range(a11 + 1, b11) if i not in paired11]
            if g10 and len(g10) == len(g11):
                for i10, i11 in zip(g10, g11):
                    s10, s11 = sig["v10"][i10], sig["v11"][i11]
                    sc = score(s10, s11) if s10 is not None and s11 is not None else 0.0
                    self.pairs.append((self.funcs["v10"][i10], self.funcs["v11"][i11], "order", round(sc, 3)))
        self.pairs.sort(key=lambda p: p[0]["entry"])
        self._entries10 = [p[0]["entry"] for p in self.pairs]
        self._build_data()
        self._build_alignment()

    @staticmethod
    def _lis(pairs):
        # pairs sorted by i10; find the longest subsequence increasing in i11
        tails, idx, prev = [], [], [None] * len(pairs)
        for n, (_, j) in enumerate(pairs):
            k = bisect.bisect_left(tails, j)
            if k == len(tails):
                tails.append(j)
                idx.append(n)
            else:
                tails[k] = j
                idx[k] = n
            prev[n] = idx[k - 1] if k else None
        out, n = [], idx[-1] if idx else None
        while n is not None:
            out.append(pairs[n])
            n = prev[n]
        return out[::-1]

    def _in_text(self, k, a):
        lo, hi = self.seg[k]["text"]
        return lo <= a < hi

    def _in_image(self, k, a):
        return self.seg[k]["text"][0] <= a < self.seg[k]["bss"][1]

    def _build_data(self):
        votes = collections.defaultdict(collections.Counter)
        for f10, f11, method, sc in self.pairs:
            if method != "exact" and sc < 0.9:
                continue
            if f10["span"] != f11["span"] or f10["entry"] & 2 or f10["span"] % 4 or f10["thumb"]:
                continue
            w10 = words(self.code["v10"], f10["entry"], f10["span"])
            w11 = words(self.code["v11"], f11["entry"], f11["span"])
            for p10, p11 in zip(ldr_literal_targets(f10["entry"], w10), ldr_literal_targets(f11["entry"], w11)):
                try:
                    a = struct.unpack_from("<I", self.code["v10"], p10 - BASE)[0]
                    b = struct.unpack_from("<I", self.code["v11"], p11 - BASE)[0]
                except struct.error:
                    continue
                if self._in_image("v10", a) and self._in_image("v11", b) and not self._in_text("v10", a):
                    votes[a][b] += 1
        for a, c in votes.items():
            b, n = c.most_common(1)[0]
            if n * 2 > sum(c.values()):
                self.data_pairs[a] = b
        self._data_keys = sorted(self.data_pairs)

    def _align(self, a10, e10, a11, e11, unit, norm):
        """Align [a10,e10) with [a11,e11); add the identical runs to self._runs."""
        n10, n11 = e10 - a10, e11 - a11
        if n10 <= 0 or n11 <= 0 or n10 > MAX_ALIGN or n11 > MAX_ALIGN:
            return
        s10 = norm(self.code["v10"], a10, n10)
        s11 = norm(self.code["v11"], a11, n11)
        # identical head and tail first: most pieces differ little or not at all
        m = min(len(s10), len(s11))
        head = 0
        while head < m and s10[head] == s11[head]:
            head += 1
        tail = 0
        while tail < m - head and s10[-1 - tail] == s11[-1 - tail]:
            tail += 1
        if head:
            self._runs.append((a10, a11, head * unit))
        if tail:
            self._runs.append((a10 + (len(s10) - tail) * unit, a11 + (len(s11) - tail) * unit, tail * unit))
        mid10, mid11 = s10[head : len(s10) - tail], s11[head : len(s11) - tail]
        if not mid10 or not mid11:
            return
        sm = difflib.SequenceMatcher(None, mid10, mid11, autojunk=False)
        for i, j, n in sm.get_matching_blocks():
            if n:
                self._runs.append((a10 + (head + i) * unit, a11 + (head + j) * unit, n * unit))

    def _build_alignment(self):
        """Identical runs between the versions, for addresses that are not function entries.

        .text is cut at each paired function's entry; each piece is aligned with its
        counterpart by instruction (branch targets and image addresses masked). The
        initialised data is cut at each data pair and aligned byte by byte, which places
        strings exactly even where 1.1 changed the strings before them.
        """
        self._runs = []
        lo10, hi10 = self.seg["v10"]["text"]
        lo11, hi11 = self.seg["v11"]["text"]
        cuts = [(lo10, lo11)] + [(p[0]["entry"], p[1]["entry"]) for p in self.pairs] + [(hi10, hi11)]
        for (a10, a11), (b10, b11) in zip(cuts, cuts[1:]):
            a10, b10 = a10 & ~3, b10 & ~3
            a11, b11 = a11 & ~3, b11 & ~3
            self._align(a10, b10, a11, b11, 4, lambda c, a, n: normalize(words(c, a, n - n % 4)))
        dlo10, dhi10 = hi10, self.seg["v10"]["data"][1]
        dlo11, dhi11 = hi11, self.seg["v11"]["data"][1]
        anchors = self._lis(
            sorted((a, b) for a, b in self.data_pairs.items() if dlo10 <= a < dhi10 and dlo11 <= b < dhi11)
        )
        cuts = [(dlo10, dlo11)] + anchors + [(dhi10, dhi11)]
        for (a10, a11), (b10, b11) in zip(cuts, cuts[1:]):
            self._align(a10, b10, a11, b11, 1, lambda c, a, n: c[a - BASE : a - BASE + n])
        self._runs.sort()
        self._run_keys = [r[0] for r in self._runs]

    def aligned(self, addr):
        i = bisect.bisect_right(self._run_keys, addr) - 1
        if i >= 0:
            a10, a11, n = self._runs[i]
            if addr < a10 + n:
                return a11 + addr - a10
        return None

    # ---- queries
    def function_at(self, addr):
        """The pair whose 1.0 function contains addr, or None."""
        i = bisect.bisect_right(self._entries10, addr) - 1
        if i < 0:
            return None
        f10, f11, method, sc = self.pairs[i]
        if f10["entry"] <= addr < f10["entry"] + max(f10["span"], 4):
            return self.pairs[i]
        return None

    def to_v11(self, addr):
        """(v11 address, how) or (None, reason)."""
        if self._in_text("v10", addr):
            p = self.function_at(addr)
            if p is not None and p[0]["entry"] == addr:
                return p[1]["entry"], "function-%s" % p[2]
            new = self.aligned(addr)
            if new is not None:
                return new, "text-aligned"
            return None, "code 1.1 changed"
        if addr in self.data_pairs:
            return self.data_pairs[addr], "data-pool"
        new = self.aligned(addr)
        if new is not None:
            return new, "data-aligned"
        i = bisect.bisect_right(self._data_keys, addr) - 1
        if i < 0:
            return None, "no data pair below"
        below = self._data_keys[i]
        delta_below = self.data_pairs[below] - below
        # trust the offset only when the next pair above agrees on it
        if i + 1 < len(self._data_keys):
            above = self._data_keys[i + 1]
            if self.data_pairs[above] - above == delta_below:
                return addr + delta_below, "data-between"
        return addr + delta_below, "data-nearest"


def main():
    fn10 = load_functions(os.path.join(REPO, "build", "decomp", "v10_functions.csv"))
    fn11 = load_functions(os.path.join(REPO, "build", "decomp", "v11_functions.csv"))
    vm = VersionMap(fn10, fn11)

    if len(sys.argv) > 1:  # look up addresses: version_map.py 0x1f6524 ...
        for arg in sys.argv[1:]:
            new, how = vm.to_v11(int(arg, 16))
            print("%s -> %s  (%s)" % (arg, "%08x" % new if new is not None else "?", how))
        return 0

    out = os.path.join(REPO, "symbols", "version_map.csv")
    with open(out, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["kind", "v10", "v11", "size10", "size11", "method", "score"])
        for f10, f11, method, sc in vm.pairs:
            w.writerow(["function", "%08x" % f10["entry"], "%08x" % f11["entry"], f10["size"], f11["size"], method, sc])
        for a in sorted(vm.data_pairs):
            w.writerow(["data", "%08x" % a, "%08x" % vm.data_pairs[a], "", "", "pool", ""])

    by = collections.Counter(p[2] for p in vm.pairs)
    changed = [p for p in vm.pairs if p[2] == "order" and (p[3] < 1.0 or p[0]["span"] != p[1]["span"])]
    paired10 = {p[0]["entry"] for p in vm.pairs}
    paired11 = {p[1]["entry"] for p in vm.pairs}
    rep = os.path.join(REPO, "build", "decomp", "version_map_report.txt")
    with open(rep, "w") as f:
        f.write("functions: v10 %d  v11 %d\n" % (len(fn10), len(fn11)))
        f.write("paired: %d (exact %d, order %d)\n" % (len(vm.pairs), by["exact"], by["order"]))
        f.write("unpaired: v10 %d  v11 %d\n" % (len(fn10) - len(paired10), len(fn11) - len(paired11)))
        f.write("data pairs: %d\n\n" % len(vm.data_pairs))
        f.write("order-paired functions that differ (size or instructions):\n")
        for f10, f11, _method, sc in changed:
            f.write(
                "  %08x -> %08x  size %d -> %d  score %.3f  %s\n"
                % (f10["entry"], f11["entry"], f10["size"], f11["size"], sc, f10["name"])
            )
        f.write("\nunpaired 1.0 functions:\n")
        for fn in fn10:
            if fn["entry"] not in paired10:
                f.write("  %08x size %d %s\n" % (fn["entry"], fn["size"], fn["name"]))
        f.write("\nunpaired 1.1 functions:\n")
        for fn in fn11:
            if fn["entry"] not in paired11:
                f.write("  %08x size %d %s\n" % (fn["entry"], fn["size"], fn["name"]))
    print(open(rep).read().split("\n\n")[0])
    print("wrote", out, "and", rep)


if __name__ == "__main__":
    sys.exit(main())
