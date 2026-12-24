/* armcc 5.04 b82 matched TU. */
/* FUN_004c4d64 (0x4C4D64): starts animation 11, resets the turn at +0xF34 and moves to FUN_00415f8c. Written from
 * the game's code. */
#include "global.h"

struct Unk4C4D64;

typedef struct Unk4C4D64Sub {
    /* 0x00 */ char unk_00[0x26];
    /* 0x26 */ Vec3s unk_26;
    /* 0x2C */ s16 unk_2C;
    /* 0x30 */ f32 unk_30;
} Unk4C4D64Sub;

typedef struct Unk4C4D64 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xC74];
    /* 0xEFC */ void (*actionFunc)(struct Unk4C4D64* self, PlayState* play);
    /* 0xF00 */ char unk_F00[0x34];
    /* 0xF34 */ Unk4C4D64Sub unk_F34;
    /* 0xF68 */ char unk_F68[0x18];
    /* 0xF80 */ s16 unk_F80;
} Unk4C4D64;

extern "C" {

void FUN_004c4d64(Unk4C4D64* self) {
    Unk4C4D64Sub* sub = &self->unk_F34;

    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)11, -6.0f);
    sub->unk_26.x = 0;
    sub->unk_26.y = 0;
    sub->unk_26.z = 0;
    sub->unk_30 = 0.1f;
    sub->unk_2C = 800;
    self->unk_F80 = 0;
    self->actionFunc = FUN_00415f8c;
}
}
