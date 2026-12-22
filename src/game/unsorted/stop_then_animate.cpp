/* armcc 5.04 b82 matched TU. */
/* FUN_00281c84 (0x281C84): slows to a stop, and when its timer is out starts its next animation, with a sound, for a
 * time of its own. Written from the game's code. */
#include "global.h"

typedef struct Unk281C84 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1A];
    /* 0x212 */ s16 timer;
    /* 0x214 */ char unk_214[0xC];
    /* 0x220 */ void (*actionFunc)(struct Unk281C84*, PlayState*);
    /* 0x224 */ char unk_224[0x5FC];
    /* 0x820 */ SkelAnime skelAnime;
} Unk281C84;

extern "C" {

void FUN_00281c84(Unk281C84* self, PlayState* play) {
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 2.5f);
    if (self->timer == 0) {
        self->actionFunc = FUN_00281d48;
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)8, -10.0f);
        self->timer = (s16)(Rand_ZeroFloat(25.0f) + 25.0f) * 3.0f * 0.5f + 0.5f;
        Actor_PlaySfx(&self->actor, 0x10004C8);
    }
}
}
