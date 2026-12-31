"""history.py: the progress report's headline, now and at every commit that changed it.

The history reads progress/report.json at each commit in git's log. Each version of the file is parsed once: its
headline is kept in a cache by the file's git object id, so a later run reads only the versions it has not seen.
"""

import json
import os
import subprocess

REPORT = "progress/report.json"
CACHE_FORMAT = 1  # raise it when headline() changes: older caches are then ignored


def category(report, cid):
    for c in report.get("categories", []):
        if c.get("id") == cid:
            return c
    return None


def headline(report):
    """The game's own code: the report's `game` category (tools/progress_categories.py), which
    leaves out ARM's runtime library and Nintendo's SDK; the whole report if it has none."""
    game = category(report, "game")
    m = game["measures"] if game else report["measures"]
    code = int(m.get("total_code", 0))
    done = int(m.get("matched_code", 0))
    return {
        "matched_code": done,
        "total_code": code,
        "matched_code_percent": 100.0 * done / code if code else 0.0,
        "matched_functions": int(m.get("matched_functions", 0)),
        "total_functions": int(m.get("total_functions", 0)),
        "source_files": sum(1 for u in report["units"] if (u.get("metadata") or {}).get("source_path")),
        "apart": [
            dict(name=c["name"], total_code=int(c["measures"].get("total_code", 0)))
            for c in report.get("categories", [])
            if c.get("id") != "game" and int(c["measures"].get("total_code", 0))
        ],
    }


def git(root, *args, data=None):
    return subprocess.run(["git", *args], cwd=root, input=data, capture_output=True, check=True).stdout


def head_commit(root):
    try:
        return git(root, "rev-parse", "HEAD").decode().strip()
    except (OSError, subprocess.CalledProcessError):
        return None


def versions(root):
    """[(commit, date, subject, object id of the report)] for each commit that changed the report, oldest first."""
    log = git(root, "log", "--reverse", "--format=%H %cI %s", "--", REPORT).decode()
    commits = [line.split(" ", 2) for line in log.splitlines()]
    names = "".join("%s:%s\n" % (c[0], REPORT) for c in commits).encode()
    found = git(root, "cat-file", "--batch-check=%(objectname) %(objecttype)", data=names).decode().splitlines()
    return [
        (sha, date, subject, line.split()[0])
        for (sha, date, subject), line in zip(commits, found)
        if line.endswith(" blob")
    ]


def load_cache(path):
    try:
        with open(path) as f:
            cache = json.load(f)
    except (OSError, ValueError):
        return {}
    return cache["headlines"] if cache.get("format") == CACHE_FORMAT else {}


def history(root, cache_path=None):
    """The headline at every commit that changed the report, oldest first. A version that is not a report is left out."""
    try:
        commits = versions(root)
    except (OSError, subprocess.CalledProcessError):
        return []
    cached = load_cache(cache_path) if cache_path else {}
    headlines = {}
    for _sha, _date, _subject, blob in commits:
        if blob in headlines:
            continue
        if blob in cached:
            headlines[blob] = cached[blob]
            continue
        try:
            headlines[blob] = headline(json.loads(git(root, "cat-file", "blob", blob)))
        except (ValueError, KeyError):
            headlines[blob] = None
    if cache_path and headlines != cached:
        os.makedirs(os.path.dirname(cache_path), exist_ok=True)
        with open(cache_path, "w") as f:
            json.dump({"format": CACHE_FORMAT, "headlines": headlines}, f)
    return [
        dict(commit=sha, date=date, subject=subject, **headlines[blob])
        for sha, date, subject, blob in commits
        if headlines[blob]
    ]
