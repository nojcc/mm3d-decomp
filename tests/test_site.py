"""site/build.py: the badge and the site print the same figures, all from the committed report."""

import json
import os
import re
import sys

import pytest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "site"))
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


@pytest.mark.parametrize("v,top", [(0.066, 0.1), (0.04, 0.05), (0.021, 0.025), (3.2, 5), (0, 1.0)])
def test_nice_top(v, top):
    assert site.nice_top(v) == pytest.approx(top)


def test_code_map_splits_a_function_across_squares():
    rows = [
        dict(address=0x1000, size=0x2000, code=0x1800, thumb=False, kind="func"),
        dict(address=0x3000, size=0x1000, code=0x1000, thumb=False, kind="pad"),
    ]
    funcs = [dict(address=0x1000, status=site.DECOMPILED)]
    cells = site.code_map(rows, funcs, 0x1000, 0x4000)
    assert cells == [[0x1000, 0x1000, 0x1000], [0x2000, 0x800, 0x800], [0x3000, 0, 0]]


@pytest.fixture(scope="module")
def built(tmp_path_factory):
    out = str(tmp_path_factory.mktemp("site"))
    site.build(out, repo="owner/repo")
    with open(os.path.join(ROOT, site.REPORT)) as f:
        report = json.load(f)
    return out, report


def read(out, name):
    with open(os.path.join(out, name)) as f:
        return f.read()


def test_badge_and_page_agree_with_the_report(built):
    out, report = built
    game = [c for c in report.get("categories", []) if c["id"] == "game"]
    m = game[0]["measures"] if game else report["measures"]
    percent = site.pct(100.0 * int(m["matched_code"]) / int(m["total_code"]))
    code = json.loads(read(out, "badges/code.json"))
    assert code["schemaVersion"] == 1
    assert code["message"] == percent
    functions = json.loads(read(out, "badges/functions.json"))
    assert functions["schemaVersion"] == 1
    assert functions["message"] == "%s / %s" % (
        "{:,}".format(m["matched_functions"]),
        "{:,}".format(m["total_functions"]),
    )
    index = read(out, "index.html")
    assert '<p class="hero-figure">%s</p>' % percent in index
    assert "{:,}".format(m["matched_functions"]) in index
    progress = json.loads(read(out, "data/progress.json"))
    assert progress["percent"] == percent
    assert progress["matched_code"] == int(m["matched_code"])


def test_function_list_matches_the_report(built):
    out, report = built
    m = report["measures"]
    data = json.loads(read(out, "data/functions.json"))
    assert len(data["rows"]) == m["total_functions"]
    decompiled = [r for r in data["rows"] if r[4] == site.DECOMPILED]
    assert len(decompiled) == m["matched_functions"]
    assert sum(r[2] for r in decompiled) == int(m["matched_code"])
    assert all(r[5] >= 0 for r in decompiled)
    addresses = [r[0] for r in data["rows"]]
    assert addresses == sorted(addresses)


def test_no_unescaped_script_end_in_embedded_data(built):
    out, _ = built
    index = read(out, "index.html")
    blob = re.search(r'<script type="application/json" id="site-data">(.*?)</script>', index, re.S).group(1)
    json.loads(blob)


def test_headline_is_the_game_category():
    m = dict(total_code="100", matched_code="10", matched_functions=1, total_functions=10)
    g = dict(total_code="80", matched_code="10", matched_functions=1, total_functions=8)
    r = dict(total_code="20", matched_code="0", matched_functions=0, total_functions=2)
    report = dict(
        measures=m,
        units=[],
        categories=[dict(id="game", name="Game", measures=g), dict(id="runtime", name="Runtime", measures=r)],
    )
    h = site.headline(report)
    assert h["total_code"] == 80 and h["matched_code_percent"] == 12.5
    assert h["apart"] == [dict(name="Runtime", total_code=20)]


def test_treemap_units_cover_the_code(built):
    out, report = built
    index = read(out, "index.html")
    blob = re.search(r'<script type="application/json" id="site-data">(.*?)</script>', index, re.S).group(1)
    units = json.loads(blob)["units"]
    assert sum(u[2] for u in units) == int(report["measures"]["total_code"])
    assert all(0 <= u[3] <= u[2] for u in units)
    assert [u[2] for u in units] == sorted((u[2] for u in units), reverse=True)


def test_treemap_units_refuse_a_short_total():
    report = dict(
        measures=dict(total_code="100"),
        units=[
            dict(
                name="src/a", measures=dict(total_code="60", matched_code="60"), metadata=dict(source_path="src/a.cpp")
            )
        ],
    )
    with pytest.raises(ValueError):
        site.treemap_units(report, 0x100000, 0x200000)
