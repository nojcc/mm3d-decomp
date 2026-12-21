/* armcc 5.04 b82 matched TU. */
/* FUN_00126c50 (0x126C50): returns the first (signed) byte of the five-byte entry for the id at +0x42C, or 0 when the
 * id is 0; the table D_0061F8D4 starts at id 10 (callers 0x116630, 0x5A6FC0 and two more). FUN_00606a7c
 * (0x606A7C) returns the third byte the same way (the Ocarina screen's callers), FUN_006065fc (0x6065FC) the fourth
 * (callers 0x5A6FC0 and 0x5A7860) and FUN_00606a58 (0x606A58) the second (callers 0x5A7860 and 0x5A7D00). Written from
 * the game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk126C50Entry {
    /* 0x0 */ s8 unk_0;
    /* 0x1 */ s8 unk_1;
    /* 0x2 */ s8 unk_2;
    /* 0x3 */ s8 unk_3;
    /* 0x4 */ s8 unk_4;
} Unk126C50Entry; // size = 0x5

typedef struct Unk126C50 {
    /* 0x000 */ char unk_000[0x42C];
    /* 0x42C */ s32 unk_42C;
} Unk126C50;

extern "C" {

extern Unk126C50Entry D_0061F8D4[];

s32 FUN_00126c50(Unk126C50* self) {
    s32 id = self->unk_42C;

    if (id == 0) {
        return 0;
    }
    return D_0061F8D4[id - 10].unk_0;
}

s32 FUN_00606a7c(Unk126C50* self) {
    s32 id = self->unk_42C;

    if (id == 0) {
        return 0;
    }
    return D_0061F8D4[id - 10].unk_2;
}

s32 FUN_006065fc(Unk126C50* self) {
    s32 id = self->unk_42C;

    if (id == 0) {
        return 0;
    }
    return D_0061F8D4[id - 10].unk_3;
}

s32 FUN_00606a58(Unk126C50* self) {
    s32 id = self->unk_42C;

    if (id == 0) {
        return 0;
    }
    return D_0061F8D4[id - 10].unk_1;
}
}
