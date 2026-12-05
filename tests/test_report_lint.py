"""report_lint: a hand-edited headline is caught; the committed report is consistent."""

import copy

import report_lint


def report():
    def fn(name, size, pct):
        return {"name": name, "size": str(size), "fuzzy_match_percent": pct}

    def unit(name, funcs):
        tc = sum(int(f["size"]) for f in funcs)
        mc = sum(int(f["size"]) for f in funcs if f["fuzzy_match_percent"] == 100.0)
        mf = sum(1 for f in funcs if f["fuzzy_match_percent"] == 100.0)
        return {
            "name": name,
            "functions": funcs,
            "measures": {
                "total_code": str(tc),
                "matched_code": str(mc),
                "total_functions": len(funcs),
                "matched_functions": mf,
                "matched_code_percent": 100.0 * mc / tc,
                "matched_functions_percent": 100.0 * mf / len(funcs),
            },
        }

    units = [unit("src/a", [fn("A", 24, 100.0), fn("B", 40, 99.5)]), unit("asm/x", [fn("C", 36, 0.0)])]
    return {
        "measures": {
            "total_code": "100",
            "matched_code": "24",
            "total_functions": 3,
            "matched_functions": 1,
            "matched_code_percent": 24.0,
            "matched_functions_percent": 100.0 / 3,
            "total_units": 2,
        },
        "units": units,
    }


def test_consistent_report_passes():
    assert report_lint.lint_report(report()) == []


def test_inflated_matched_code_fails():
    r = report()
    r["measures"]["matched_code"] = "64"
    r["measures"]["matched_code_percent"] = 64.0
    assert any("matched_code is 64" in p for p in report_lint.lint_report(r))


def test_percent_that_disagrees_fails():
    r = report()
    r["measures"]["matched_code_percent"] = 50.0
    assert any("matched_code_percent" in p for p in report_lint.lint_report(r))


def test_function_in_two_units_fails():
    r = report()
    r["units"][1]["functions"].append(copy.deepcopy(r["units"][0]["functions"][0]))
    assert any("in both" in p for p in report_lint.lint_report(r))


def test_unit_count_fails():
    r = report()
    r["measures"]["total_units"] = 3
    assert any("total_units" in p for p in report_lint.lint_report(r))


def test_committed_report_is_consistent():
    assert report_lint.main([]) == 0
