/* armcc 5.04 b82 matched TU. */
/* FUN_0023d2ac (0x23D2AC): fills the record FUN_00229128 (record_fill_229128.cpp) fills, with three words of its own
 * at +0xC to +0x14 and the float at +0x18, 2 at +0x20, and the low byte of D_006A0160 at +0x8, read as +0x8 from
 * D_006A0158 as FUN_00229128 reads it (callers 0x23CF44 and 0x23ED9C). Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk6A0158 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk6A0158;

typedef struct Unk229128 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ u8 unk_20;
} Unk229128;

extern "C" {

extern Unk6A0158 D_006A0158;

void FUN_0023d2ac(Unk229128* self, u8 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    self->unk_20 = 2;
    self->unk_08 = D_006A0158.unk_8;
    self->unk_09 = arg1;
    self->unk_0C = arg2;
    self->unk_10 = arg3;
    self->unk_14 = arg4;
    self->unk_18 = arg5;
}
}
