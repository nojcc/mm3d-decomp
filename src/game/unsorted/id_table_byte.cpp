/* armcc 5.04 b82 matched TU. */
/* The message window's five-byte entry for its mode (+0x42C), D_0061F8D4, which starts at mode 10; 0 when the mode is
 * 0. FUN_00126c50 (0x126C50) returns the first byte (callers 0x116630, 0x5A6FC0 and two more), FUN_00606a58
 * (0x606A58) the second (0x5A7860 and 0x5A7D00), FUN_00606a7c (0x606A7C) the third (the Ocarina screen's functions),
 * FUN_006065fc (0x6065FC) the fourth (0x5A6FC0 and 0x5A7860) and FUN_006065d8 (0x6065D8) the fifth (0x5A7D00).
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"
#include "z3Dmessage.h"

typedef struct Unk126C50Entry {
    /* 0x0 */ s8 unk_0;
    /* 0x1 */ bool unk_1;
    /* 0x2 */ bool unk_2;
    /* 0x3 */ s8 unk_3;
    /* 0x4 */ s8 unk_4;
} Unk126C50Entry; // size = 0x5

extern "C" {

extern Unk126C50Entry D_0061F8D4[];

s32 FUN_00126c50(MessageWindow* self) {
    s32 id = self->msgMode;

    if (id == 0) {
        return 0;
    }
    return D_0061F8D4[id - 10].unk_0;
}

bool FUN_00606a7c(MessageWindow* self) {
    s32 id = self->msgMode;

    if (id == 0) {
        return false;
    }
    return D_0061F8D4[id - 10].unk_2;
}

s32 FUN_006065fc(MessageWindow* self) {
    s32 id = self->msgMode;

    if (id == 0) {
        return 0;
    }
    return D_0061F8D4[id - 10].unk_3;
}

bool FUN_00606a58(MessageWindow* self) {
    s32 id = self->msgMode;

    if (id == 0) {
        return false;
    }
    return D_0061F8D4[id - 10].unk_1;
}
s32 FUN_006065d8(MessageWindow* self) {
    s32 id = self->msgMode;

    if (id == 0) {
        return 0;
    }
    return D_0061F8D4[id - 10].unk_4;
}
}
