"""tools/code_layout.py: the call decoder and the order measure."""

import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))
import code_layout as L  # noqa: E402


def test_calls():
    code = struct.pack(
        "<4I",
        0xEB000002,  # bl +8 words: 0x100000 + 8 + 8
        0xFA000002,  # blx to Thumb at 0x100004 + 8 + 8
        0xFB000002,  # blx with H set: 2 bytes further
        0xEA000002,  # b: not a call
    )
    assert L.calls(code, 0x100000, 16) == {0x100010, 0x100014, 0x10001A}


def test_inversions():
    assert L.inversions(["a", "b", "c"], ["a", "b", "c"]) == 0
    assert L.inversions(["a", "b", "c"], ["c", "b", "a"]) == 3
    assert L.inversions(["a", "b", "c"], ["b", "a", "c"]) == 1
