"""symbols.py: read symbols/functions.csv, where C++ functions also carry their mangled name.

symbols/functions.csv has five columns:

  vaddr     the function's address (USA 1.1)
  name      the project's name for it, as docs and the site show it (AnimPlayerList_Update)
  mangled   for a C++ function, the symbol armcc gives it (_ZN14AnimPlayerList6UpdateEv);
            empty for a function compiled with C linkage
  candidate           for a FUN_<address> whose code matches a zeldaret function too ambiguous to
                      name it by (tools/checks/name_evidence.py), that function's name; or libctru's
                      or Azahar's name for an SDK function (docs/sdk.md)
  candidate_evidence  why it is a candidate and what evidence is missing

A function's *symbol* is its mangled name if it has one, else its name: that is what compiled
objects, the objdiff targets and progress/report.json call it. demangle() turns the subset of
Itanium-ABI names the project uses back into Class::Method, to find the definition in a source.

Imported by compile.py, tools/targets.py, tools/site/build.py and tools/checks/text_coverage.py.
"""

import csv
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FUNCTIONS = os.path.join(ROOT, "symbols", "functions.csv")


def load(path=FUNCTIONS):
    """[{vaddr, name, mangled, candidate}] in file order; missing file: []."""
    if not os.path.exists(path):
        return []
    with open(path) as f:
        return [
            dict(
                vaddr=int(r["vaddr"], 16),
                name=r["name"],
                mangled=r.get("mangled") or "",
                candidate=r.get("candidate") or "",
            )
            for r in csv.DictReader(f)
        ]


def symbol(row):
    return row["mangled"] or row["name"]


def addresses(path=FUNCTIONS):
    """Every name and every mangled name -> address."""
    out = {}
    for r in load(path):
        out[r["name"]] = r["vaddr"]
        if r["mangled"]:
            out[r["mangled"]] = r["vaddr"]
    return out


def symbols_at(path=FUNCTIONS):
    """address -> symbol (the mangled name for C++)."""
    return {r["vaddr"]: symbol(r) for r in load(path)}


def names_at(path=FUNCTIONS):
    """address -> the project's name."""
    return {r["vaddr"]: r["name"] for r in load(path)}


_SOURCE_NAME = re.compile(r"(\d+)")


def _source_names(s, i):
    """Read <length><identifier>... from s[i:]; return ([identifiers], next index)."""
    out = []
    while i < len(s) and s[i].isdigit():
        m = _SOURCE_NAME.match(s, i)
        n = int(m.group(1))
        i = m.end()
        out.append(s[i : i + n])
        i += n
    return out, i


# The copy of a virtual function that the compiler puts in a second base's vtable: _ZThn4_N3Foo3getEv for Foo::get.
_THUNK = re.compile(r"^_ZThn?\d+_")
_OPERATORS = {"nw": "operator new", "na": "operator new[]", "dl": "operator delete", "da": "operator delete[]"}


def demangle(sym):
    """Class::Method for _ZN[K]<names>E..., name for _Z<name>...; constructors and destructors as
    Class::Class and Class::~Class; a second base's copy of a virtual function as the function it copies. None for
    anything else."""
    sym = _THUNK.sub("_Z", sym)
    if not sym.startswith("_Z"):
        return None
    i = 2
    if sym.startswith("N", i):
        i += 1
        if sym.startswith("K", i):
            i += 1
        parts = []
        while i < len(sym) and sym[i] != "E":
            names, j = _source_names(sym, i)
            if names:
                parts += names
                i = j
            elif sym[i] == "C" and sym[i + 1 : i + 2] in ("1", "2", "3") and parts:
                parts.append(parts[-1])
                i += 2
            elif sym[i] == "D" and sym[i + 1 : i + 2] in ("0", "1", "2") and parts:
                parts.append("~" + parts[-1])
                i += 2
            else:
                return None
        if i >= len(sym) or len(parts) < 2:
            return None
        return "::".join(parts)
    if sym[i : i + 2] in _OPERATORS:  # a global operator: _ZdlPv is operator delete(void*)
        return _OPERATORS[sym[i : i + 2]]
    names, j = _source_names(sym, i)
    return names[0] if len(names) == 1 else None
