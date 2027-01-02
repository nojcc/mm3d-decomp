/* armcc 5.04 b82 matched TU. */
/* FUN_00156e8c (0x156E8C): the index of a value in the 16-entry table at 0x6308F0, 0xFF when it is not there.
 * FUN_00157908 (0x157908): the index of a value in the 10-entry table at 0x6308A0, 0xFF when it is not there.
 * FUN_001579a0 (0x1579A0): the index of a value in the 10-entry table at 0x6308C8, 0xFF when it is not there.
 * FUN_00157a38 (0x157A38): the index of a value in the 14-entry table at 0x630930, 0xFF when it is not there.
 * FUN_00157b18 (0x157B18): the index of a value in the 8-entry table at 0x630968, 0xFF when it is not there.
 * FUN_00195028 (0x195028): the index of a value in the 8-entry table at 0x630A08, 0 when it is not there.
 * FUN_001950c8 (0x1950C8): the index of a value in the 8-entry table at 0x630A18, 0 when it is not there. Written
 * from the game's code. */
#include "global.h"
#include "unk_630898.h"

extern "C" {

u32 FUN_00156e8c(u32 value) {
    Unk630898Words16 table = D_00630898.unk_058;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0xFF;
}

s32 FUN_00157908(u32 value) {
    Unk630898Words10 table = D_006308A0;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0xFF;
}

s32 FUN_001579a0(u32 value) {
    Unk630898Words10 table = D_006308C8;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0xFF;
}

s32 FUN_00157a38(u32 value) {
    Unk630898Words14 table = D_00630930;
    s32 i;

    for (i = 0; i < 14; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0xFF;
}

s32 FUN_00157b18(u32 value) {
    Unk630898Words8 table = D_00630898.unk_0D0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0xFF;
}

s32 FUN_00195028(s32 value) {
    Unk630898Halves8 table = D_00630898.unk_170;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0;
}

s32 FUN_001950c8(s32 value) {
    Unk630898Halves8 table = D_00630898.unk_180;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0;
}
}
