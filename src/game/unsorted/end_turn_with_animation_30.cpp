/* armcc 5.04 b82 matched TU. */
/* FUN_003793c0 (0x3793C0): slows down and turns to the player, then starts its animation 30 and FUN_0026f858 for 30 to
 * 56 frames. Written from the game's code. */
#include "global.h"

typedef void (*Unk3793C0ActionFunc)(struct Unk3793C0* self, PlayState* play);

typedef struct Unk3793C0 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ Unk3793C0ActionFunc actionFunc;
    /* 0x01FC */ char unk_01FC[0x8];
    /* 0x0204 */ s16 timer;
    /* 0x0206 */ char unk_0206[0x42];
    /* 0x0248 */ SkelAnime skelAnime;
    /* 0x02D4 */ char unk_02D4[0x54E0];
    /* 0x57B4 */ u8 unk_57B4;
    /* 0x57B5 */ u8 unk_57B5;
    /* 0x57B6 */ char unk_57B6[0x72];
    /* 0x5828 */ f32 unk_5828;
} Unk3793C0;

extern "C" {

void FUN_003793c0(Unk3793C0* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 3.0f);
    if (self->actor.bgCheckFlags & 0x18) {
        self->actor.speed = 0.0f;
    }
    Math_ApproachS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 3, 0x3000);
    if (self->timer == 0) {
        self->actionFunc = FUN_0026f858;
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)30, 1.5f, 0.0f, 0.0f, 0, 0.0f);
        self->timer = (Rand_ZeroFloat(26.0f) + 30.0f) * 3.0f * 0.5f + 0.5f;
        self->unk_5828 = 0.0f;
        self->unk_57B4 = 0;
        self->unk_57B5 = 0;
    }
}
}
