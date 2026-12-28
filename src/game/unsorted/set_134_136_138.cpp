/* FUN_005e1778 (0x5E1778): stores two halfwords at +0x134/+0x136 and a byte at +0x138 of the draw description
 * (Unk79CEC0Desc), first setting flag 0x400 at +0x1C unless the second halfword is 0x62C8 (callers 0x3C5F64 and
 * 0x59D220).
 * FUN_005e1a8c (0x5E1A8C): stores a halfword at +0x140 and six bytes at +0x142..+0x147 (same callers).
 * FUN_003002fc (0x3002FC) clears the description, FUN_005e1a14 (0x5E1A14) stores one of its 16 words at +0x18C and
 * FUN_005e1ad8 (0x5E1AD8) its halfword at +0x13C (same callers).
 * Written from the game's code: no zeldaret counterpart. */
#include "unk_79cec0.h"

extern "C" void FUN_003002fc(Unk79CEC0Desc* self) {
    memset(self, 0, sizeof(Unk79CEC0Desc));
}

extern "C" void FUN_005e1778(Unk79CEC0Desc* self, s16 arg1, s16 arg2, u8 arg3) {
    if (arg2 != 0x62C8) {
        self->flags |= 0x400;
    }
    self->unk_134 = arg1;
    self->unk_136 = arg2;
    self->unk_138 = arg3;
}

extern "C" void FUN_005e1a14(Unk79CEC0Desc* self, s32 index, void* value) {
    self->unk_18C[index] = value;
}

extern "C" void FUN_005e1a8c(Unk79CEC0Desc* self, s16 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    self->unk_140 = arg1;
    self->unk_142 = arg2;
    self->unk_143 = arg3;
    self->unk_144 = arg4;
    self->unk_145 = arg5;
    self->unk_146 = arg6;
    self->unk_147 = arg7;
}

extern "C" void FUN_005e1ad8(Unk79CEC0Desc* self, u16 value) {
    self->unk_13C = value;
}
