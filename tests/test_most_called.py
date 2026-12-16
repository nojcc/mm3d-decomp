"""The caller count behind config/us/most_called.csv."""

import most_called


def test_callers_counts_distinct_direct_sources_only():
    refs = {
        # 1 is called twice by 2 (call and branch), once by 3, from itself, and pointed to by 4
        1: {(2, "call"), (2, "branch"), (3, "veneer"), (1, "call"), (4, "pointer")},
        5: {(6, "pointer")},
    }
    assert most_called.callers(refs) == {1: 2, 5: 0}
