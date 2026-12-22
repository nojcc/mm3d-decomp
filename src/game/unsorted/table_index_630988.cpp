/* armcc 5.04 b82 matched TU. */
/* FUN_00132bc0 (0x132BC0): the index of a value in the 6-entry table at 0x630988, 0 when it is not there.
 * FUN_00132cbc (0x132CBC): the index of a value in the 4-entry table at 0x6309A0, 2 when it is not there. Written
 * from the game's code. */
#include "global.h"
#include "unk_630898.h"

extern "C" {

s32 FUN_00132bc0(u32 value) {
    Unk630898Words6 table = D_00630898.unk_0F0;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 0;
}

s32 FUN_00132cbc(u32 value) {
    Unk630898Words4 table = D_00630898.unk_108;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 2;
}
}
