# Reviewing pull requests

A checklist for whoever reviews a pull request, and for contributors who want to check their
own work first. CI runs `tools/check.py` without the game: formatting, lint, tests, the leak
guard, the report checks and the C objects (the "Checks" section of
[`CONTRIBUTING.md`](./CONTRIBUTING.md)). Don't review formatting by hand; if CI is red, that comes
first. Everything below needs a person, and the first section needs your own copy of the game.

Be specific in review comments: point at the line, and say what to change and why. Approve when
the change is right, even if you would have written it differently. Style alone is a suggestion,
not a blocker, unless [`docs/STYLE.md`](./docs/STYLE.md) says otherwise.

## 1. Does it match?

CI cannot build the game, so a reviewer does:

```bash
git fetch origin pull/<number>/head:pr-<number> && git switch pr-<number>
tools/docker-build.sh python3 tools/check.py   # everything, including the build and the report
```

- [ ] `build/us/code.bin: OK`. If not, it is not mergeable: `compile.py` names the functions
      that differ.
- [ ] `tools/progress.sh` gives the same report the PR commits: `git diff progress/report.json`
      shows nothing after running it. A hand-edited or stale report is a blocker.
- [ ] The report's new matched functions are the ones the PR adds, and nothing else changed
      status.

## 2. The C

- [ ] Each function is in the right file, `src/game/<file>.cpp`, named as the game's asserts,
      the N64 game or OoT3D name it ([`src/README.md`](./src/README.md)).
- [ ] Its name is in `symbols/functions.csv` at the right address, or it is `FUN_<address>`. A
      C++ member function's row has its mangled symbol in the `mangled` column, and the class
      is declared once, in its header; no hand-written vtable calls.
- [ ] It reads like code a person would write. No `goto` or meaningless temporaries that exist
      only to force a match, unless a comment says why and nothing cleaner matches.
- [ ] Types are honest: a field the code treats as signed is declared signed, pointers have
      their real type, no casts that only paper over a wrong declaration.
- [ ] `static` helpers are there because the original inlined them, and a comment says so.
- [ ] C under `#ifdef NON_MATCHING` says what still differs, and does what the original does.
- [ ] A file-and-line argument is a `LOC_` symbol from `include/source_locations.h`, not a string
      literal.
- [ ] Data a file defines (tables, statics, its own globals) has each object's address in
      `symbols/data.csv` with the file as its `unit`: the build places it there and compares it with the
      game ([`docs/build_pipeline.md`](./docs/build_pipeline.md#data-units)). A global no C file defines
      yet is `extern`, with its address there too.
- [ ] `config/duplicate_types.csv` has no new entry and no larger count: each type, macro
      and helper is defined once, each global has one type, and fields are reached by name.

## 3. Code from other projects

- [ ] C taken from zeldaret/oot3d or zeldaret/mm carries the credit comment: repository,
      license, commit, file ([`docs/STYLE.md`](./docs/STYLE.md)).
- [ ] The comment names every change from the original body. Unchanged bodies really are
      unchanged: diff them against the cited commit.
- [ ] Only code under a license that allows it (zeldaret's is CC0). Nothing from GPL projects
      such as Project Restoration: those are evidence for names, not a source of code
      ([`docs/prior-art.md`](./docs/prior-art.md)).

## 4. Names and headers

- [ ] Every new name has its evidence in a doc, in the same PR. For C from zeldaret, a row in
      [`docs/oot3d_shared.md`](./docs/oot3d_shared.md) with the address and what the match shows.
- [ ] The evidence holds: an N64 or OoT3D name needs a byte match or a point-for-point
      alignment, not one resemblance. When in doubt, ask for a placeholder.
- [ ] Names follow zeldaret's, and new ones follow the same patterns.
- [ ] New struct fields carry their offsets, and the offsets are consistent with the fields
      around them and with the struct's size.
- [ ] Definitions taken from zeldaret headers carry a one-line credit.
- [ ] `symbols/*.csv` stay sorted by address, with 8-digit lowercase addresses and no
      duplicate names.

## 5. Docs

- [ ] Addresses are USA 1.1, or the doc's header says otherwise.
- [ ] Claims say how they were found, and partial findings are marked partial ("read, not run").
- [ ] Numbers come from the tools, not typed by hand.

## 6. No game data

The leak guard catches files, not pasted text.

- [ ] No game bytes pasted into docs or code: no hex dumps, disassembly listings longer than a
      few instructions to make a point, or extracted strings beyond what a name or a format
      needs.
- [ ] No screenshots of the game, no RomFS files, no SDK material.
- [ ] If in doubt, run `python3 tools/checks/no_game_bytes.py` on the branch. It compares every
      file in the project, added or not, with your `code.bin`.

## 7. Tools and CI

- [ ] A new tool has a docstring saying what it reads, what it writes, and its exit codes (0
      pass, 1 failure, 2 void, 77 a prerequisite is missing).
- [ ] It reads no game data in CI, and anything it downloads is pinned by version and sha256.
- [ ] New behaviour has a test in `tests/`.

## Merging

`main` only takes pull requests that pass CI (`checks` and `c-objects`), are approved, and have
every review thread resolved (CONTRIBUTING.md, "Submitting work"). CI cannot check that it
matches: approve only after section 1.

- [ ] Every commit's author is the human responsible for it. No commit, squash message included,
      is attributed to an AI agent or has an AI co-author line.
- Squash only if the commits are noise. Otherwise keep them, so each focused change stays its
  own commit.
- After merging a match, the site and badge update by themselves on the push to `main`.
