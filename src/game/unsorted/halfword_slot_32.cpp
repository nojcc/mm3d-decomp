/* FUN_005d9de4 (0x5D9DE4): returns slot <index> of 32 halfwords: 0-15 are the array at +0xD0 of an object whose class
 * has no header, 16-31 the global table at 0x7C4B24, anything else NULL (callers 0x60D740 and 0x60E7A0).
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5D9DE4 {
    /* 0x00 */ char unk_00[0xD0];
    /* 0xD0 */ u16 unk_D0[16];
};

extern "C" u16 D_007C4B24[16];

extern "C" u16* FUN_005d9de4(Unk5D9DE4* self, s32 index) {
    if (index < 16) {
        return &self->unk_D0[index];
    }
    if (index < 32) {
        return &D_007C4B24[index - 16];
    }
    return NULL;
}
