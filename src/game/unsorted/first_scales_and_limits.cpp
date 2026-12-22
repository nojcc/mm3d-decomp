/* armcc 5.04 b82 matched TU. */
/* FUN_00156a58 (0x156A58): sets its scales, its limits and its counts to their first values. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk156A58 {
    /* 0x000 */ Vec3f unk_000;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ s32 unk_01C;
    /* 0x020 */ u8 unk_020;
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ s32 unk_028;
    /* 0x02C */ char unk_02C[0x640];
    /* 0x66C */ s32 unk_66C;
} Unk156A58; // size = 0x670

extern "C" {

void FUN_00156a58(Unk156A58* self) {
    self->unk_010 = 10.0f;
    self->unk_014 = 100.0f;
    self->unk_018 = 1.0f;
    self->unk_01C = 0;
    self->unk_020 = 0;
    self->unk_024 = 0;
    self->unk_028 = 0;
    self->unk_66C = 0;
    self->unk_000.x = self->unk_000.y = self->unk_000.z = 0.8f;
    self->unk_00C = 1.0f;
}
}
