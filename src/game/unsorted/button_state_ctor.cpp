/* armcc 5.04 b82 matched TU. */
/* FUN_005a1cf0 (0x5A1CF0): the constructor of the button's state. Written from the game's code. */
#include "global.h"

struct Unk179888 {
    Unk179888();
    char x[156];
};
struct Unk5A1CF0 {
    Unk5A1CF0();
    u32 a;
    Unk179888 parts[2];
    u32 unk_13C, unk_140, unk_144, unk_148, unk_14C, unk_150;
    u8 unk_154, unk_155, unk_156, unk_157, unk_158, unk_159;
    u16 unk_15A;
};

extern "C" {

Unk5A1CF0::Unk5A1CF0() : a(0) {
    unk_13C = 0;
    unk_14C = 0;
    unk_150 = 0;
    unk_154 = 255;
    unk_155 = 0;
    unk_156 = 142;
    unk_157 = 142;
    unk_158 = 142;
    unk_159 = 0;
    unk_15A = 0;
    unk_140 = 0;
    unk_144 = 0;
    unk_148 = 0;
}
}
