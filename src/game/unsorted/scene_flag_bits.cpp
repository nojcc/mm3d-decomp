/* armcc 5.04 b82 matched TU. */
/* FUN_004f6c30 (0x4F6C30): sets bit 0x02 of the byte at +0x18 of the object at +0x18 of D_006890F4 to week event
 * flag 14, 0x04. FUN_00507a54 (0x507A54): sets bit 0x08 (and clears 0x04) of the scene flag byte at +0 when week
 * event flag 135, 0x01 is set, else the other way round. FUN_00507abc (0x507ABC): sets bit 0x02 (and clears 0x01) of
 * the scene flag byte at +0 when week event flag 20, 0x02 is set, else the other way round. FUN_00507af4 (0x507AF4):
 * sets bit 0x02 (and clears 0x01) of the scene flag byte at +8 when week event flag 20, 0x02 is set, else the other
 * way round. FUN_0050c85c (0x50C85C): sets bit 0x02 (and clears 0x01) of the scene flag byte at +8 when week event
 * flag 33, 0x80 is set, else the other way round. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004f6c30(void) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(14, 0x04))) {
        D_006890F4.flags[3].unk_0 |= 2;
    } else {
        D_006890F4.flags[3].unk_0 &= ~2;
    }
}

void FUN_00507a54(void) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(135, 0x01))) {
        D_006890F4.flags[0].unk_0 = (D_006890F4.flags[0].unk_0 & ~4) | 8;
    } else {
        D_006890F4.flags[0].unk_0 = (D_006890F4.flags[0].unk_0 & ~8) | 4;
    }
}

void FUN_00507abc(void) {
    if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(20, 0x02))) {
        D_006890F4.flags[0].unk_0 = (D_006890F4.flags[0].unk_0 & ~2) | 1;
    } else {
        D_006890F4.flags[0].unk_0 = (D_006890F4.flags[0].unk_0 & ~1) | 2;
    }
}

void FUN_00507af4(void) {
    if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(20, 0x02))) {
        D_006890F4.flags[1].unk_0 = (D_006890F4.flags[1].unk_0 & ~2) | 1;
    } else {
        D_006890F4.flags[1].unk_0 = (D_006890F4.flags[1].unk_0 & ~1) | 2;
    }
}

void FUN_0050c85c(void) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(33, 0x80))) {
        D_006890F4.flags[1].unk_0 = (D_006890F4.flags[1].unk_0 & ~1) | 2;
    } else {
        D_006890F4.flags[1].unk_0 = (D_006890F4.flags[1].unk_0 & ~2) | 1;
    }
}
}
