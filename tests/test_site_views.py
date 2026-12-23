"""site/views.py: the code views cover every function once and agree with the report; callgraph.py's table."""

import json
import os
import re
import sys

import pytest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "site"))
import callgraph  # noqa: E402
import views  # noqa: E402


@pytest.fixture(scope="module")
def built(tmp_path_factory):
    out = str(tmp_path_factory.mktemp("site"))
    with open(os.path.join(ROOT, "progress", "report.json")) as f:
        report = json.load(f)
    m = report["measures"]
    point = dict(commit="0" * 40, date="2026-01-01T00:00:00+00:00", total_code=int(m["total_code"]))
    point.update(matched_code=int(m["matched_code"]), matched_functions=m["matched_functions"])
    views.write(out, ROOT, [point], "owner/repo")
    open(os.path.join(out, "index.html"), "w").close()  # the project site's page, which the views link to
    return os.path.join(out, "views"), report


def data(out, name):
    with open(os.path.join(out, "data", name + ".js")) as f:
        return json.loads(re.match(r"const \w=(.*);\n$", f.read(), re.S).group(1))


def test_height_is_the_longest_chain_of_calls():
    # 1 calls 2 and 3, 2 calls 3; 4 and 5 call each other and 5 calls 1; 6 stands alone
    calls = {1: [2, 3], 2: [3], 4: [5], 5: [4, 1]}
    assert views.heights([1, 2, 3, 4, 5, 6], calls) == {1: 2, 2: 1, 3: 0, 4: 3, 5: 3, 6: 0}


def test_graph_covers_every_function_and_agrees_with_the_report(built):
    out, report = built
    d, m = data(out, "graph"), report["measures"]
    assert len(d["a"]) == m["total_functions"]
    assert sum(d["s"]) == int(m["total_code"])
    assert d["st"].count(views.MATCHED) == m["matched_functions"]
    assert {len(d[k]) for k in ("a", "n", "s", "f", "h", "st", "rt", "k", "c", "e")} == {len(d["a"])}
    assert all(0 <= t < len(d["a"]) for targets in d["e"] for t in targets)


def test_every_unmatched_function_is_in_one_pool(built):
    out, report = built
    x, m = data(out, "work"), report["measures"]
    assert sum(p["n"] for p in x["pools"]) == m["total_functions"] - m["matched_functions"]
    assert sum(p["b"] for p in x["pools"]) == x["left"] == int(m["total_code"]) - int(m["matched_code"])


def test_days_fill_the_gaps_and_add_up():
    points = [
        dict(date="2026-01-01T10:00:00+00:00", matched_code=10, matched_functions=1),
        dict(date="2026-01-01T12:00:00+00:00", matched_code=30, matched_functions=2),
        dict(date="2026-01-03T12:00:00+00:00", matched_code=35, matched_functions=4),
    ]
    assert views.days(points) == [
        ["2026-01-01", 30, 2, 30, 2],
        ["2026-01-02", 0, 0, 30, 2],
        ["2026-01-03", 5, 2, 35, 4],
    ]
    assert views.days([]) == []


def test_pages_load_files_that_exist(built):
    out, _ = built
    for name, _title in [("index", "")] + views.GRAPH_PAGES + views.WORK_PAGES:
        with open(os.path.join(out, name + ".html")) as f:
            text = f.read()
        for link in re.findall(r'(?:src|href)="([^"]+)"', text):
            if not link.startswith("https://"):
                assert os.path.exists(os.path.join(out, link.split("?")[0])), link


def test_call_graph_table_round_trip(tmp_path):
    refs = {0x20: {(0x10, "call"), (0x20, "call"), (0x30, "address")}, 0x30: {(0x10, "branch"), (0x20, "veneer")}}
    path = tmp_path / "call_graph.csv"
    path.write_text(callgraph.render(callgraph.direct_calls(refs)))
    assert callgraph.load_calls(str(path)) == {0x10: [0x20, 0x30], 0x20: [0x30]}
