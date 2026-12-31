"""tools/site: the site's data and the badges agree with the committed report, and cover every function once."""

import json
import os
import re
import subprocess
import sys
from xml.etree import ElementTree

import pytest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "site"))
import callgraph  # noqa: E402
import function_table  # noqa: E402
import history  # noqa: E402

import build as site  # noqa: E402


@pytest.mark.parametrize(
    "value,text",
    [
        (0, "0%"),
        (0.06607525, "0.07%"),
        (0.5, "0.50%"),
        (1.3, "1.3%"),
        (5.0, "5%"),
        (12.54, "12.5%"),
        (100, "100%"),
    ],
)
def test_pct(value, text):
    assert site.pct(value) == text


@pytest.fixture(scope="module")
def built(tmp_path_factory):
    out = str(tmp_path_factory.mktemp("site"))
    site.build(out, repo="owner/repo")
    with open(os.path.join(ROOT, history.REPORT)) as f:
        report = json.load(f)
    return out, report


def read(out, name):
    with open(os.path.join(out, name)) as f:
        return f.read()


def data(out, name):
    return json.loads(read(out, "generated/%s.json" % name))


def test_badge_images_show_the_report_and_load_nothing(built):
    out, report = built
    h = history.headline(report)
    texts = {
        "code": ("Code", site.pct(h["matched_code_percent"])),
        "functions": ("Functions", "%s / %s" % (site.num(h["matched_functions"]), site.num(h["total_functions"]))),
    }
    for name, (label, message) in texts.items():
        svg = read(out, "public/badges/%s.svg" % name)
        root = ElementTree.fromstring(svg)
        ns = "{http://www.w3.org/2000/svg}"
        assert root.get("height") == "20"
        assert root.find(ns + "title").text == "%s - %s" % (label, message)
        assert {t.text for t in root.iter(ns + "text")} == {label, message}
        # both texts end inside the badge
        assert all(
            float(t.get("x")) + float(t.get("textLength")) < float(root.get("width")) for t in root.iter(ns + "text")
        )
        # no outside font, image or style sheet
        assert "href" not in svg and "@import" not in svg and "<image" not in svg
        assert re.findall(r"https?://[^\"]+", svg) == ["http://www.w3.org/2000/svg"]
        assert set(re.findall(r"url\(([^)]*)\)", svg)) == {"#label", "#value"}


@pytest.mark.parametrize("percent", [0, 0.07, 9.9, 13.5, 100])
def test_badge_draws_every_figure(percent):
    site.badge_svg("Code", site.pct(percent))
    site.badge_svg("Functions", "%s / %s" % (site.num(0), site.num(1234567890)))


def test_headline_is_the_game_category():
    m = dict(total_code="100", matched_code="10", matched_functions=1, total_functions=10)
    g = dict(total_code="80", matched_code="10", matched_functions=1, total_functions=8)
    r = dict(total_code="20", matched_code="0", matched_functions=0, total_functions=2)
    report = dict(
        measures=m,
        units=[],
        categories=[dict(id="game", name="Game", measures=g), dict(id="runtime", name="Runtime", measures=r)],
    )
    h = history.headline(report)
    assert h["total_code"] == 80 and h["matched_code_percent"] == 12.5
    assert h["apart"] == [dict(name="Runtime", total_code=20)]


def test_functions_agree_with_the_report(built):
    out, report = built
    d, m = data(out, "functions"), report["measures"]
    n = m["total_functions"]
    assert {len(d[k]) for k in ("address", "name", "size", "status", "file", "source")} == {n}
    assert sum(d["size"]) == int(m["total_code"])
    matched = [i for i, s in enumerate(d["status"]) if s == function_table.MATCHED]
    assert len(matched) == m["matched_functions"]
    assert sum(d["size"][i] for i in matched) == int(m["matched_code"])
    assert all(delta > 0 for delta in d["address"])
    # a function has a source file exactly when a file has C for it
    assert all((s >= 0) == (st != function_table.NONE) for s, st in zip(d["source"], d["status"]))
    assert all(0 <= k < len(d["files"]) for k in d["file"])
    assert {len(data(out, "metrics")[k]) for k in ("callers", "height")} == {n}


def test_calls_point_at_functions(built):
    out, _ = built
    counts, deltas = data(out, "calls")["count"], iter(data(out, "calls")["callee"])
    callers = [0] * len(counts)
    for n in counts:
        t = 0
        for _i in range(n):
            t += next(deltas)
            callers[t] += 1
    assert next(deltas, None) is None
    assert callers == data(out, "metrics")["callers"]


def test_evidence_is_only_for_known_functions(built):
    out, _ = built
    e, n = data(out, "evidence"), len(data(out, "functions")["size"])
    assert all(0 <= i < n for i in e["counterpart"])
    assert all(0 <= i < n for _pattern, functions in e["gaps"] for i in functions)


def test_height_is_the_longest_chain_of_calls():
    # 1 calls 2 and 3, 2 calls 3; 4 and 5 call each other and 5 calls 1; 6 stands alone
    calls = {1: [2, 3], 2: [3], 4: [5], 5: [4, 1]}
    assert function_table.heights([1, 2, 3, 4, 5, 6], calls) == {1: 2, 2: 1, 3: 0, 4: 3, 5: 3, 6: 0}


@pytest.mark.parametrize(
    "path,name",
    [
        ("src/overlays/actors/ovl_En_Dg/z_en_dg.c", "game/actors/En_Dg/z_en_dg"),
        ("src/code/z_actor.c", "game/z_actor"),
        ("src/game/actors/En_Kz/z_en_kz.cpp", "game/actors/En_Kz/z_en_kz"),
        ("lib/libc.c", None),
    ],
)
def test_counterpart_file(path, name):
    assert function_table.counterpart_file(path) == name


def test_the_counterpart_is_the_best_by_the_code_alone():
    row = dict(alternatives="First 0.90; Second 0.80", counterpart="First", file="src/code/a.c")
    assert function_table.best_counterpart(row) == (True, "game/a")
    # the row picked another one, so its file is not the best one's
    assert function_table.best_counterpart(dict(row, counterpart="Second")) == (True, None)
    assert function_table.best_counterpart(dict(row, alternatives="First 0.60 not found")) == (False, None)
    assert function_table.best_counterpart(dict(row, alternatives="")) == (False, None)


def test_history_reads_each_version_once(tmp_path, monkeypatch):
    def git(*args):
        subprocess.run(["git", "-c", "user.name=n", "-c", "user.email=e", *args], cwd=tmp_path, check=True)

    def commit(text, subject):
        (tmp_path / "progress" / "report.json").write_text(text)
        git("add", "-A")
        git("commit", "-q", "--no-verify", "-m", subject)

    def report(done):
        measures = dict(total_code="100", matched_code=str(done), matched_functions=1, total_functions=2)
        return json.dumps(dict(measures=measures, units=[]))

    git("init", "-q")
    (tmp_path / "progress").mkdir()
    commit(report(10), "First one")
    commit("not a report", "Broken")
    commit(report(30), "Second one")
    cache = str(tmp_path / "cache" / "history.json")
    points = history.history(str(tmp_path), cache)
    assert [(p["subject"], p["matched_code"]) for p in points] == [("First one", 10), ("Second one", 30)]
    monkeypatch.setattr(history, "headline", None)  # calling it again would fail
    assert history.history(str(tmp_path), cache) == points


def test_call_graph_table_round_trip(tmp_path):
    refs = {0x20: {(0x10, "call"), (0x20, "call"), (0x30, "address")}, 0x30: {(0x10, "branch"), (0x20, "veneer")}}
    path = tmp_path / "call_graph.csv"
    path.write_text(callgraph.render(callgraph.direct_calls(refs)))
    assert callgraph.load_calls(str(path)) == {0x10: [0x20, 0x30], 0x20: [0x30]}
