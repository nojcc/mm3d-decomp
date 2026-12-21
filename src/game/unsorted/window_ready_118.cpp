/* FUN_001d8730 (0x1D8730): whether an object whose class has no header has a pointer at +0x2C and its byte at +0x118
 * set, and the global byte D_00656554 is set (MessageWindow_SetText and 0x1D1998 call it). Written from the game's
 * code: no zeldaret counterpart. */
#include "global.h"

struct Unk1D8730 {
    /* 0x000 */ char unk_000[0x2C];
    /* 0x02C */ void* unk_02C;
    /* 0x030 */ char unk_030[0xE8];
    /* 0x118 */ u8 unk_118;
};

extern "C" u8 D_00656554;

extern "C" bool FUN_001d8730(Unk1D8730* self) {
    if ((self->unk_02C != NULL) && self->unk_118 && D_00656554) {
        return true;
    }
    return false;
}
