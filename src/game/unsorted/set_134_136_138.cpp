/* FUN_005e1778 (0x5E1778): stores two halfwords at +0x134/+0x136 and a byte at +0x138 of an object whose class has no
 * header, first setting flag 0x400 at +0x1C unless the second halfword is 0x62C8 (callers 0x3C5F64 and 0x59D220).
 * FUN_005e1a8c (0x5E1A8C): stores a halfword at +0x140 and six bytes at +0x142..+0x147 (same callers).
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5E1778 {
    /* 0x000 */ char unk_000[0x1C];
    /* 0x01C */ u32 flags;
    /* 0x020 */ char unk_020[0x114];
    /* 0x134 */ s16 unk_134;
    /* 0x136 */ s16 unk_136;
    /* 0x138 */ u8 unk_138;
    /* 0x139 */ char unk_139[0x7];
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ u8 unk_142;
    /* 0x143 */ u8 unk_143;
    /* 0x144 */ u8 unk_144;
    /* 0x145 */ u8 unk_145;
    /* 0x146 */ u8 unk_146;
    /* 0x147 */ u8 unk_147;
};

extern "C" void FUN_005e1778(Unk5E1778* self, s16 arg1, s16 arg2, u8 arg3) {
    if (arg2 != 0x62C8) {
        self->flags |= 0x400;
    }
    self->unk_134 = arg1;
    self->unk_136 = arg2;
    self->unk_138 = arg3;
}

extern "C" void FUN_005e1a8c(Unk5E1778* self, s16 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    self->unk_140 = arg1;
    self->unk_142 = arg2;
    self->unk_143 = arg3;
    self->unk_144 = arg4;
    self->unk_145 = arg5;
    self->unk_146 = arg6;
    self->unk_147 = arg7;
}
