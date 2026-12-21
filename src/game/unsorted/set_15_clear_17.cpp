/* FUN_005d62e4 (0x5D62E4): sets the byte at +0x15 of an object whose class has no header, clears +0x17 and sets bit 1
 * of its halfword at +0x20 (callers 0x5D94D4 and 0x5DA98C). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5D62E4 {
    /* 0x00 */ char unk_00[0x15];
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ char unk_16[0x1];
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u16 flags;
};

extern "C" void FUN_005d62e4(Unk5D62E4* self) {
    self->unk_15 = true;
    self->unk_17 = false;
    self->flags |= 1;
}
