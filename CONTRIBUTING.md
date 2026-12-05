# Contributing to mm3d-decomp

This project reverse engineers *The Legend of Zelda: Majora's Mask 3D* (Nintendo
3DS, 2015, Grezzo / Nintendo). The goal is to recover the game's functions,
structures and file formats from the retail executable, with every name backed
by evidence.

> Contributions are welcome. This guide covers setup and the workflow for
> taking one function from an address to a confirmed, documented name. Small,
> self-contained functions make good first contributions (see §4). Open an
> issue to coordinate on something larger or to ask a question. By submitting
> a contribution you agree to license it under the project's
> [MIT License](./LICENSE).

---

## 1. How the project works

Read this section first.

MM3D's executable is stripped: no symbols, no RTTI names, no debug tables. The
project recovers names from three kinds of evidence, strongest first.

- **The binary's own strings.** About 280 assert strings name the original
  source file and line (`z_player.cpp(28254)`). A function whose body loads one
  of those strings belongs to that file. This is the anchor for placing code in
  modules.
- **Structural alignment.** The engine descends from *Majora's Mask* on the N64,
  which [zeldaret/mm](https://github.com/zeldaret/mm) has decompiled. A 3DS
  function that matches an N64 function's calls, constants and control flow
  point for point can take its name. One resemblance is not enough.
- **Live behavior.** Writing a field in the running game and watching the
  result confirms what it is. A name confirmed this way says so in its doc.

A name with none of this evidence stays a placeholder (`FUN_00204430`,
`unk_68`). A wrong name costs more than a missing one.

---

## 2. One-time setup

Follow [README → Setup](./README.md#setup). In short: supply your own legally
dumped and decrypted USA copy, extract `.code` with `tools/extract_code.py`,
import it into Ghidra at base `0x00100000`, then decompile by address with
`tools/DumpDecomp.py`.

Disassemble the unpatched USA 1.1 executable (see [README → Build](./README.md#build)).
Addresses from 1.0, or from Project Restoration's 1.0-layout output, do not line up; convert
them with `python3 tools/version_map.py <address>`.

---

## 3. Repository layout

You will use these paths often:

| Path | What it is |
|---|---|
| `include/z3D.h` | structures, globals and constants of USA 1.1, with offsets in `/* 0x.. */` comments |
| `symbols/functions.csv` | named functions, `vaddr,name`, sorted by address |
| `docs/<subsystem>.md` | findings per subsystem, with the evidence for each name |
| `docs/formats/` | RomFS file formats |
| `docs/code_layout.md` | how the functions of the 1.0 image map onto the 104 source files (to be regenerated for 1.1) |
| `docs/re-frontier.md` | the ordered list of RE steps, with status, evidence and gaps |
| `tools/` | extraction, Ghidra scripts and attribution |
| `build/decomp/` | raw decompiler output, regenerated locally (gitignored) |

---

## 4. The per-function workflow

### Step 0. Pick a target

Good first targets:

- A function placed in a module (`docs/code_layout.md`) that has no name yet.
- A callee of an already-named function, where the caller's N64 counterpart
  tells you what to expect. `docs/player_port.md` lists several.
- An open gap in `docs/re-frontier.md`.

### Step 1. Decompile it

```bash
MM3D_DECOMP_OUT=$PWD/build/decomp DECOMP_TARGETS=0x0022a4c8 \
  analyzeHeadless build/ghidra-mm3d mm3d -process -noanalysis \
    -scriptPath tools -postScript DumpDecomp.py
```

If Ghidra did not split the function out, `tools/FindPlayerUpdate.py` can
force-create it at the address of its `STMFD` prologue.

### Step 2. Align it

Find the N64 function it corresponds to in zeldaret/mm. Compare calls,
constants, struct offsets and control flow. Write down each point that lines up.
`docs/player_port.md` ("Role pinned") shows the level of evidence expected.

### Step 3. Confirm it

Where you can, confirm the function or field in the running game. Record what
you did and what you saw.

### Step 4. Record it

In the same commit:

- Add the name to `symbols/functions.csv`, keeping the file sorted by address.
- Add or correct the structures and fields you learned in `include/z3D.h`.
- Write the evidence in the subsystem's doc under `docs/`.
- Update the matching step in `docs/re-frontier.md` if there is one.

---

## 5. Rules

1. **Evidence before names.** Every name in `symbols/functions.csv` and
   `include/z3D.h` must be backed by a doc that says how it was found. Do not
   name anything on a guess. Use `FUN_<addr>`, `DAT_<addr>` or `unk_<offset>`
   until you have the evidence.

2. **No game data.** Never commit the ROM, `.code`, RomFS files, extracted
   assets, screenshots of copyrighted content, or Nintendo SDK material.
   `.gitignore` covers the usual paths; check `git status` before you commit.

3. **Regenerate, don't type.** Counts and percentages in the docs come from
   the tools. Rerun them instead of editing the numbers by hand.

4. **Say what is not known.** A doc that states its gaps ("read, not run";
   "only seen in South Clock Town") is worth more than one that sounds
   complete. Mark partial findings as partial.

5. **One focused change per commit.** Start the commit subject with a short
   scope, for example `docs(player): Player_Init's handler table` or
   `fix(symbols): ...`. Keep unrelated fixes out.

---

## 6. Submitting work

### Fork and pull request

Work in a branch on your fork, then open a pull request against `main`. Review
and merge happen on the pull request, and your commits keep your authorship.

These make a PR easier to merge:

- **One focused change per PR.** A named function, a structure, a file format
  or a single new tool. Smaller PRs get reviewed and merged sooner.
- **Open an issue first for tooling changes.** Discuss new scripts and workflow
  changes in an issue before you write them.
- **Ask when unsure.** If you do not know whether something is worth doing,
  open an issue before you spend time on it.

Names and documentation fixes need no issue. Open the PR directly.

---

## 7. Quick reference

| Task | Command |
|---|---|
| Extract `.code` from a dump | `python3 tools/extract_code.py <dump>.3ds scratch/mm3d.code` |
| Decompile a function | `DECOMP_TARGETS=0x... analyzeHeadless ... -postScript DumpDecomp.py` |
| Force-create a missed function | `analyzeHeadless ... -postScript FindPlayerUpdate.py` |
| Re-derive source-file attribution | `python3 tools/run_source_attribution.py` |
| Look up a named function | `grep -i <name> symbols/functions.csv` |

Start by naming one small function end to end. It covers the whole loop in an
afternoon.
