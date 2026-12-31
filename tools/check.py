#!/usr/bin/env python3
"""check.py: every check the project has, in one command. The git hooks and CI run it.

    python3 tools/check.py              everything (what the pre-push hook runs)
    python3 tools/check.py --quick      formatting and lint only (the pre-commit hook)
    python3 tools/check.py --fix        apply the formatters and lint fixes, then check
    python3 tools/check.py --only tests,lint-py
    python3 tools/check.py --skip objects

Checks, in order:

  format-c      clang-format (.clang-format, zeldaret/mm's) on src/ and include/
  format-py     ruff format (ruff.toml)
  lint-py       ruff check
  lint-sh       shellcheck on the shell scripts and git hooks
  types         tools/checks/duplicate_types.py: no new type, macro or helper defined twice, function or global
                declared in two files or field reached by a fixed byte offset, and config/duplicate_types.csv, the
                cases there already are, did not grow since $DIFF_BASE (below)
  tests         the pytest suite
  game-data     the leak guard (tools/checks/ci_no_game_data.sh) on the changes since
                $DIFF_BASE, by default the upstream branch or origin/main
  report        report_lint.py, text_coverage.py and placed_match.py (every placed C function
                scores 100% in objdiff) on the committed report, and matched_kept.py --count
                (config/us/matched.csv lists as many functions as the report)
  site          the project site's data and badges (tools/site/build.py); the site made from them has its own checks
                (site/Dockerfile)
  objects       compile.py --objects: src/ compiles, with and without -DNON_MATCHING, and every
                function names a real entry (needs the compiler)
  context       compile.py --context-deps: lists the placed functions whose match depends on
                the NON_MATCHING context (inlining or data); a list, it does not fail
  build         compile.py: the full build and its md5 (needs your code.bin)
  matched       tools/checks/matched_kept.py: every function matched at HEAD (config/us/matched.csv
                as committed) is still placed by the build, by address; it names any that is lost
                and the file it was in (needs the build)
  names         tools/checks/name_evidence.py: a matched name whose code shape is ambiguous has
                independent evidence, or is FUN_<address> (CONTRIBUTING section 6, rule 1; needs the
                build and tools/candidates.py compile's counterparts)
  game-bytes    no_game_bytes.py: no file in the project holds bytes of your code.bin
  locations     tools/source_locations.py, code_layout.py, runtime_library.py and
                progress_categories.py, each with --check: the location symbols, attribution,
                layout and runtime-library pages and the progress categories are current; and, where
                the Ghidra export is present, gen_functions.py --check: config/us/functions.csv is
                what the generator writes (needs your code.bin)
  report-fresh  tools/progress.sh regenerates the report, config/us/call_graph.csv and unmatched.csv; they and
                config/us/matched.csv must equal the committed ones, and its matched code must be exactly the placed C functions'
                (code_progress.py)

The tools are pinned in docker/requirements.txt, and their versions are checked: a
different clang-format or ruff formats differently. Run it in the build image
(tools/docker-build.sh python3 tools/check.py), as the hooks do, or after
pip install -r docker/requirements.txt, as CI does.

A check whose input is legitimately absent is skipped and says so: the five that need
your code.bin skip without one (CI never has it). Everything else that cannot run is a
failure, so a missing tool or compiler cannot pass silently.

Exit codes: 0 every check that ran passed, 1 a check failed.
"""

import argparse
import os
import re
import shutil
import subprocess
import sys
import time

import repo_files

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REQUIREMENTS = os.path.join(ROOT, "docker", "requirements.txt")
C_SUFFIXES = (".c", ".cpp", ".h", ".hpp")


class Skip(Exception):
    pass


class Fail(Exception):
    pass


def run(cmd, **kw):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)
    out = (r.stdout + r.stderr).strip()
    if r.returncode != 0:
        raise Fail(out or "%s exited %d" % (cmd[0], r.returncode))
    return out


def tracked(*patterns, root=ROOT):
    """The project's files matching the git pathspecs: tracked ones and new ones git does not ignore."""
    return repo_files.files(*patterns, root=root)


def pins():
    with open(REQUIREMENTS) as f:
        return dict(line.strip().split("==") for line in f if "==" in line and not line.startswith("#"))


def tool(name, version_args=("--version",), package=None):
    """The path of a pinned tool, after checking its version against docker/requirements.txt."""
    path = shutil.which(name)
    if not path:
        raise Fail(
            "%s is not installed. Run the checks in the build image (tools/docker-build.sh "
            "python3 tools/check.py) or pip install -r docker/requirements.txt" % name
        )
    want = pins().get(package or name)
    got = run([path, *version_args])
    if want and want.split(".")[:3] != (re.findall(r"\d+(?:\.\d+)+", got) or [""])[0].split(".")[:3]:
        raise Fail("%s is %s; the project pins %s (docker/requirements.txt)" % (name, got, want))
    return path


def c_files():
    return [p for p in tracked("src", "include") if p.endswith(C_SUFFIXES)]


def format_c(fix):
    cf = tool("clang-format")
    files = c_files()
    if fix:
        run([cf, "-i", *files])
    run([cf, "--dry-run", "--Werror", *files])
    return "%d files" % len(files)


def format_py(fix):
    ruff = tool("ruff")
    if fix:
        run([ruff, "format", "."])
    return run([ruff, "format", "--check", "."]).splitlines()[-1]


def lint_py(fix):
    ruff = tool("ruff")
    if fix:
        subprocess.run([ruff, "check", "--fix", "."], cwd=ROOT, capture_output=True)
    return run([ruff, "check", "."]).splitlines()[-1]


def lint_sh(fix):
    sc = tool("shellcheck", package="shellcheck-py")
    files = tracked("*.sh", ".githooks/*")
    run([sc, *files])
    return "%d files" % len(files)


def types(fix):
    cmd = [sys.executable, "tools/checks/duplicate_types.py", "--base", diff_base()]
    return run(cmd + (["--write"] if fix else [])).splitlines()[-1]


def tests(fix):
    out = run([sys.executable, "-m", "pytest", "-q", "tests"])
    return out.splitlines()[-1]


def diff_base():
    if os.environ.get("DIFF_BASE"):
        return os.environ["DIFF_BASE"]
    r = subprocess.run(
        ["git", "rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{upstream}"],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    return r.stdout.strip() if r.returncode == 0 else "origin/main"


def game_data(fix):
    base = diff_base()
    env = dict(os.environ, DIFF_BASE=base)
    r = subprocess.run(["bash", "tools/checks/ci_no_game_data.sh"], cwd=ROOT, capture_output=True, text=True, env=env)
    out = (r.stdout + r.stderr).strip()
    if r.returncode == 2 and "empty by construction" in out:
        # Nothing committed since the base. Check the working tree's tracked files instead.
        r = subprocess.run(
            ["bash", "tools/checks/ci_no_game_data.sh", *tracked(".")], cwd=ROOT, capture_output=True, text=True
        )
        out = (r.stdout + r.stderr).strip()
    if r.returncode != 0:
        raise Fail(out)
    return out.splitlines()[-1] if out else "clean"


def report(fix):
    a = run([sys.executable, "tools/checks/report_lint.py"])
    b = run([sys.executable, "tools/checks/text_coverage.py"])
    m = run([sys.executable, "tools/checks/placed_match.py"])
    k = run([sys.executable, "tools/checks/matched_kept.py", "--count"])
    return "; ".join(x.splitlines()[-1] for x in (a, b, m, k))


def site(fix):
    return run([sys.executable, "tools/site/build.py"])


def objects(fix):
    return run([sys.executable, "compile.py", "--objects"]).splitlines()[-1]


def context(fix):
    # A list, not a gate: the placed functions that match only with the NON_MATCHING context compiled in.
    return run([sys.executable, "compile.py", "--context-deps"]).splitlines()[-1]


def have_game():
    if not os.path.exists(os.path.join(ROOT, "orig", "us", "code.bin")):
        raise Skip("no orig/us/code.bin (python3 tools/extract_code.py <dump> orig/us)")


def build(fix):
    have_game()
    return run([sys.executable, "compile.py"]).splitlines()[-1]


def matched(fix):
    have_game()
    head = subprocess.run(["git", "show", "HEAD:config/us/matched.csv"], cwd=ROOT, capture_output=True, text=True)
    if head.returncode != 0:
        raise Skip("config/us/matched.csv is not committed yet")
    base = os.path.join(ROOT, "build", "matched_head.csv")
    with open(base, "w") as f:
        f.write(head.stdout)
    r = subprocess.run(
        [sys.executable, "tools/checks/matched_kept.py", "--base", base], cwd=ROOT, capture_output=True, text=True
    )
    out = (r.stdout + r.stderr).strip()
    if r.returncode == 77:
        raise Skip(out.splitlines()[-1])
    if r.returncode != 0:
        raise Fail(out)
    return out.splitlines()[-1]


def names(fix):
    r = subprocess.run([sys.executable, "tools/checks/name_evidence.py"], cwd=ROOT, capture_output=True, text=True)
    out = (r.stdout + r.stderr).strip()
    if r.returncode == 77:
        raise Skip(out.splitlines()[-1])
    if r.returncode != 0:
        raise Fail(out)
    return out.splitlines()[-1]


def game_bytes(fix):
    have_game()
    return run([sys.executable, "tools/checks/no_game_bytes.py"]).splitlines()[-1]


def locations(fix):
    have_game()
    generated = ["tools/code_layout.py", "tools/runtime_library.py", "tools/progress_categories.py"]
    if fix:
        for tool in ["tools/source_locations.py"] + generated:
            run([sys.executable, tool])
    a = run([sys.executable, "tools/source_locations.py", "--check"]).splitlines()[-1]
    if os.path.exists(os.path.join(ROOT, "build", "decomp", "v11_functions.csv")):
        run([sys.executable, "tools/gen_functions.py", "--check"])  # its input is a local Ghidra export
    for tool in generated:
        run([sys.executable, tool, "--check"])
    return a + "; code_layout.md, runtime_library.md and progress_categories.csv current"


def report_fresh(fix):
    have_game()
    run(["sh", "tools/progress.sh"])
    run([sys.executable, "tools/checks/matched_kept.py", "--write"])
    fresh = ["progress/report.json", "objdiff.json"]
    fresh += ["config/us/%s.csv" % name for name in ("matched", "unmatched", "call_graph")]
    r = subprocess.run(["git", "diff", "--quiet", "--", *fresh], cwd=ROOT)
    if r.returncode != 0:
        raise Fail(
            "tools/progress.sh changed one of %s: the committed files are stale. Commit the regenerated files."
            % ", ".join(fresh)
        )
    return "the committed report is current; " + run([sys.executable, "tools/checks/code_progress.py"]).splitlines()[-1]


CHECKS = [
    ("format-c", format_c, True),
    ("format-py", format_py, True),
    ("lint-py", lint_py, True),
    ("lint-sh", lint_sh, True),
    ("types", types, True),
    ("tests", tests, False),
    ("game-data", game_data, False),
    ("report", report, False),
    ("site", site, False),
    ("objects", objects, False),
    ("context", context, False),
    ("build", build, False),
    ("matched", matched, False),
    ("names", names, False),
    ("game-bytes", game_bytes, False),
    ("locations", locations, False),
    ("report-fresh", report_fresh, False),
]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--quick", action="store_true", help="formatting and lint only")
    ap.add_argument("--fix", action="store_true", help="apply formatters and lint fixes first")
    ap.add_argument("--only", help="comma-separated check names")
    ap.add_argument("--skip", help="comma-separated check names")
    args = ap.parse_args()
    names = [n for n, _, _ in CHECKS]
    only = set(args.only.split(",")) if args.only else None
    skip = set(args.skip.split(",")) if args.skip else set()
    for n in (only or set()) | skip:
        if n not in names:
            ap.error("unknown check %r; checks: %s" % (n, ", ".join(names)))

    failed = []
    for name, fn, quick in CHECKS:
        if (only and name not in only) or name in skip or (args.quick and not quick):
            continue
        t = time.time()
        try:
            msg = fn(args.fix)
            print("PASS  %-12s %s (%.1fs)" % (name, msg, time.time() - t), flush=True)
        except Skip as e:
            print("SKIP  %-12s %s" % (name, e), flush=True)
        except Fail as e:
            failed.append(name)
            print("FAIL  %-12s" % name, flush=True)
            for line in str(e).splitlines()[-40:]:
                print("      " + line)
    if failed:
        print("\n%d check(s) failed: %s" % (len(failed), ", ".join(failed)))
        if any(n in failed for n in ("format-c", "format-py", "lint-py")):
            print("Formatting and lint fixes: tools/docker-build.sh python3 tools/check.py --fix --quick")
        return 1
    print("\nall checks passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
