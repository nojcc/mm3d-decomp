#!/usr/bin/env python3
"""duplicate_types.py: one definition per type, macro and helper, one declaration per function and global, and fields
instead of byte offsets.

    python3 tools/checks/duplicate_types.py                  check src/ and include/ against the allowlist
    python3 tools/checks/duplicate_types.py --base origin/main   also: the allowlist did not grow since that commit
    python3 tools/checks/duplicate_types.py --write          drop from the allowlist what is fixed
    python3 tools/checks/duplicate_types.py --list           print every case with its file and line

It reads the source as text and counts six things:

  type     a struct, class, union or enum name with more than one definition (value: how many)
  global   a global declared in more than one file, or with more than one type (value: how many files or types)
  function a function declared in more than one file; its definition does not count (value: how many files)
  macro    a macro with a value and more than one definition, in one file or several (value: how many). An effect's
           names for its registers (#define rScale regs[1]) do not count: they belong to their file, as in mm
  helper   a static or inline function with a body in more than one file (value: how many files)
  offset   a fixed byte offset from a pointer, instead of a field: a cast through char* or u8* plus a
           constant, or a pointer plus a constant cast to another pointer type (key: the file, value: how many)

The cases the project already has are in config/duplicate_types.csv (kind,name,count,why). It can only shrink:
a case that is not listed fails, and so does a listed one that is fixed or smaller until --write removes it.
--write never adds a case. A moved file takes its offsets along by hand: the total may not grow.

Exit codes: 0 nothing new, 1 something is.
"""

import argparse
import collections
import csv
import io
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import repo_files  # noqa: E402

ROOT = repo_files.ROOT
ALLOWLIST = "config/duplicate_types.csv"
FIELDS = ["kind", "name", "count", "why"]
C_SUFFIXES = (".c", ".cpp", ".h", ".hpp")
KEYWORDS = {"struct", "class", "union", "enum"}
# The fixed-width types' two spellings are one type.
SAME = {
    "uint8_t": "u8", "int8_t": "s8", "uint16_t": "u16", "int16_t": "s16", "uint32_t": "u32", "int32_t": "s32",
    "uint64_t": "u64", "int64_t": "s64", "int": "s32", "float": "f32", "double": "f64",
}  # fmt: skip

COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
NUMBER = r"(?:0[xX][0-9A-Fa-f]+|\d+)"
# (char*)x + 0x10, (u8*)&y->z - 4: the operand is a name, a member path, a call or a bracketed expression.
OPERAND = (
    r"&?(?:\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)|[A-Za-z_]\w*)(?:(?:->|\.)\w+|\[[^\]]*\]|\((?:[^()]|\([^()]*\))*\))*"
)
BYTE_CAST = r"\(\s*(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:char|u8|s8|uint8_t|int8_t)\s*\*\s*\)"
BYTE_OFFSET = re.compile(BYTE_CAST + r"\s*" + OPERAND + r"\s*\)?\s*[+-]\s*" + NUMBER + r"\b")
# *(u32*)(self + 8)
CAST_OFFSET = re.compile(
    r"\(\s*(?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*(?:\s+const)?\s*\*+\s*\)\s*\(\s*"
    + OPERAND
    + r"\s*\+\s*"
    + NUMBER
    + r"\s*\)"
)
DEFINITION = re.compile(r"\b(?:struct|class|union|enum)\s+([A-Za-z_]\w*)\s*(?::(?!:)[^;{()]*)?\{")
TYPEDEF = re.compile(r"\btypedef\s+(?:struct|union|enum)\s*([A-Za-z_]\w*)?\s*\{")
# A prototype without its semicolon: what comes before the name, the name and the parameters.
PROTOTYPE = re.compile(r"([^()=]*[\s*&])([A-Za-z_]\w*)\s*\((.*)\)\s*", re.S)
NOT_A_TYPE = {"return", "typedef", "static", "using", "else", "goto", "delete", "new", "friend"}
# A macro with a value, except an effect's name for one of its registers.
MACRO = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?:\(|[ \t]+(?!regs\[)\S)", re.M)
KINDS = ("type", "global", "function", "macro", "helper", "offset")
EXTERN = re.compile(r"\bextern\s+(?!\")([^;{}()=]*?[\s*&])([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*);")


def blank(text):
    """The text with comments and literals replaced by spaces, so that offsets and lines stay."""
    return COMMENT.sub(lambda m: re.sub(r"[^\n]", " ", m.group()), text)


def closing(text, i):
    """The index after the brace that closes the one at i."""
    depth = 0
    for m in re.compile(r"[{}]").finditer(text, i):
        depth += 1 if m.group() == "{" else -1
        if depth == 0:
            return m.end()
    return len(text)


def definitions(text):
    """(name, offset) of each named type the text defines; a typedef that repeats its tag counts once."""
    found = []
    typedefs = {}
    for m in TYPEDEF.finditer(text):
        end = closing(text, m.end() - 1)
        alias = re.match(r"\s*([A-Za-z_]\w*)\s*;", text[end:])
        typedefs[m.end()] = (m.group(1), alias.group(1) if alias else None)
    for m in DEFINITION.finditer(text):
        found.append((m.group(1), m.start()))
    for end, (tag, alias) in typedefs.items():
        if alias and alias != tag:
            found.append((alias, end))
    return found


def top_level(text):
    """The text with preprocessor lines and what is in braces blanked, except the braces of extern "C"."""
    text = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group()), text, flags=re.M)
    out = []
    linkage = []
    for part in re.split(r"([{}])", text):
        inside = not all(linkage)
        if part == "{":
            linkage.append(not inside and bool(re.search(r"\bextern\s*$", out[-1])))
        elif part == "}":
            if linkage:
                linkage.pop()
        elif inside:
            part = re.sub(r"[^\n]", " ", part)
        out.append(part)
    return "".join(out)


def signatures(text, after):
    """(what comes before the name, name, parameters, offset) of each top-level function followed by after."""
    end = 0
    for part in re.split(r"([;{}])", top_level(text)):
        start = end + len(part) - len(part.lstrip())
        end += len(part)
        m = PROTOTYPE.fullmatch(part.strip())
        if m and text[end : end + 1] == after:
            yield m.group(1), m.group(2), m.group(3), start + m.start(2)


def prototypes(text):
    """(name, offset) of each function the text declares without defining it."""
    found = []
    for before, name, params, i in signatures(text, ";"):
        # void (*D_1[])(int); is a global that holds functions
        if not NOT_A_TYPE & set(re.findall(r"\w+", before)) and "::" not in before and not params.startswith("*"):
            found.append((name, i))
    return found


def helpers(text):
    """(name, offset) of each static or inline function the text defines."""
    return [(n, i) for before, n, _, i in signatures(text, "{") if re.search(r"\b(static|inline)\b", before)]


def type_of(words, dims):
    """A declared type in one spelling: no struct keyword, one name per fixed-width type, no first array size."""
    names = [SAME.get(w, w) for w in re.findall(r"\w+|[*&]", words) if w not in KEYWORDS and w != "const"]
    sizes = [re.sub(r"\s", "", d) for d in re.findall(r"\[([^\]]*)\]", dims)]
    return " ".join(names) + ("[]" + "".join("[%s]" % d for d in sizes[1:]) if sizes else "")


def offsets(text):
    spans = [m.span() for m in BYTE_OFFSET.finditer(text)]
    for m in CAST_OFFSET.finditer(text):
        if not any(a < m.end() and m.start() < b for a, b in spans):
            spans.append(m.span())
    return [a for a, _ in sorted(spans)]


def scan(paths, root=ROOT):
    """{kind: {name: [(path, line, detail)]}} for every definition, declaration and offset in the files."""
    out = {k: collections.defaultdict(list) for k in KINDS}
    for path in sorted(paths):
        with open(os.path.join(root, path), errors="replace") as f:
            text = blank(f.read())

        def line(i, text=text):
            return text.count("\n", 0, i) + 1

        for name, i in definitions(text):
            out["type"][name].append((path, line(i), ""))
        for m in EXTERN.finditer(text):
            out["global"][m.group(2)].append((path, line(m.start()), type_of(m.group(1), m.group(3))))
        for name, i in prototypes(text):
            out["function"][name].append((path, line(i), ""))
        for m in MACRO.finditer(text):
            out["macro"][m.group(1)].append((path, line(m.start()), ""))
        for name, i in helpers(text):
            out["helper"][name].append((path, line(i), ""))
        for i in offsets(text):
            out["offset"][path].append((path, line(i), ""))
    return out


def cases(found):
    """{(kind, name): count}: what the allowlist has to cover."""
    counts = {(kind, n): len(v) for kind in ("type", "macro") for n, v in found[kind].items() if len(v) > 1}
    for name, v in found["global"].items():
        n = max(len({p for p, _, _ in v}), len({t for _, _, t in v}))
        if n > 1:
            counts["global", name] = n
    for kind in ("function", "helper"):
        for name, v in found[kind].items():
            files = {p for p, _, _ in v}
            if len(files) > 1:
                counts[kind, name] = len(files)
    counts.update({("offset", n): len(v) for n, v in found["offset"].items()})
    return counts


def read(text):
    rows = list(csv.DictReader(io.StringIO(text)))
    return {(r["kind"], r["name"]): (int(r["count"]), r["why"]) for r in rows}


def write(path, allowed):
    with open(path, "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(FIELDS)
        for (kind, name), (count, why) in sorted(allowed.items(), key=lambda x: (KINDS.index(x[0][0]), x[0][1])):
            w.writerow([kind, name, count, why])


def compare(counts, allowed):
    """(new, fixed): what the source has beyond the allowlist, and what the allowlist has beyond the source."""
    new = {k: n for k, n in counts.items() if n > allowed.get(k, (0, ""))[0]}
    fixed = {k: counts.get(k, 0) for k, (n, _) in allowed.items() if counts.get(k, 0) < n}
    return new, fixed


def grown(allowed, base, kinds=KINDS):
    """The entries of the allowlist that an earlier one does not cover, for the kinds its check counted; offsets may
    move between files."""
    out = [k for k, (n, _) in allowed.items() if k[0] in kinds and k[0] != "offset" and n > base.get(k, (0, ""))[0]]
    total = [sum(n for (kind, _), (n, _) in a.items() if kind == "offset") for a in (allowed, base)]
    if total[0] > total[1]:
        out.append(("offset", "%d in all, %d before" % tuple(total)))
    return sorted(out)


def describe(key, found):
    kind, name = key
    where = found[kind].get(name, [])
    if kind == "offset":
        return "%s: fixed byte offsets at lines %s" % (name, ", ".join(str(ln) for _, ln, _ in where))
    if kind in ("type", "macro", "helper"):
        return "%s is defined %d times: %s" % (name, len(where), ", ".join("%s:%d" % w[:2] for w in where))
    if kind == "function" or len({t for _, _, t in where}) == 1:
        return "%s is declared in %d places: %s" % (name, len(where), ", ".join("%s:%d" % w[:2] for w in where))
    seen = {}
    for path, ln, t in where:
        seen.setdefault(t, "%s:%d" % (path, ln))
    return "%s is declared as %s" % (name, ", ".join("'%s' (%s)" % x for x in seen.items()))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--base", help="a commit whose allowlist this one may not exceed")
    ap.add_argument("--write", action="store_true", help="drop from the allowlist what is fixed")
    ap.add_argument("--list", action="store_true", help="print every case")
    args = ap.parse_args()

    found = scan([p for p in repo_files.files("src", "include") if p.endswith(C_SUFFIXES)])
    counts = cases(found)
    if args.list:
        for key in sorted(counts):
            print(describe(key, found))
        return 0

    path = os.path.join(ROOT, ALLOWLIST)
    with open(path) as f:
        allowed = read(f.read())
    new, fixed = compare(counts, allowed)
    if args.write and fixed:
        for key, n in fixed.items():
            if n:
                allowed[key] = (n, allowed[key][1])
            else:
                del allowed[key]
        write(path, allowed)
        fixed = {}
    problems = [describe(k, found) for k in sorted(new)]
    problems += [
        "%s %s is fixed or smaller: python3 tools/checks/duplicate_types.py --write" % k for k in sorted(fixed)
    ]
    if args.base:
        old, check = (
            subprocess.run(["git", "show", "%s:%s" % (args.base, f)], cwd=ROOT, capture_output=True, text=True)
            for f in (ALLOWLIST, "tools/checks/duplicate_types.py")
        )
        if old.returncode == 0:
            counted = [k for k in KINDS if '"%s"' % k in check.stdout]
            problems += [
                "%s has a new entry: %s %s" % (ALLOWLIST, *k) for k in grown(allowed, read(old.stdout), counted)
            ]
    if problems:
        print("\n".join(problems))
        print(
            "Define a type, macro or helper once, in the header that owns it; declare a function or global once, in a header; name the "
            "field instead of its offset (docs/STYLE.md)."
        )
        return 1
    kinds = collections.Counter(k for k, _ in allowed)
    print(
        "duplicate_types: nothing new; the allowlist has %d type name(s), %d global(s), %d function(s), "
        "%d macro(s), %d helper(s) and %d byte offset(s) in %d file(s)"
        % (
            kinds["type"],
            kinds["global"],
            kinds["function"],
            kinds["macro"],
            kinds["helper"],
            sum(n for (k, _), (n, _) in allowed.items() if k == "offset"),
            kinds["offset"],
        )
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
