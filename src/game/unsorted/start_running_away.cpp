/* armcc 5.04 b82 matched TU. */
/* FUN_002c718c (0x2C718C): turns to its angle once its animation is past frame 10, and once it is told to runs away for
 * 150 frames. Written from the game's code. */
#include "global.h"

struct Unk2C718C;
typedef void (*Unk2C718CActionFunc)(struct Unk2C718C* self, PlayState* play);

typedef struct Unk2C718C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ Unk2C718CActionFunc actionFunc;
    /* 0x288 */ char unk_288[0x88E];
    /* 0xB16 */ u8 unk_B16;
    /* 0xB17 */ char unk_B17[0x3];
    /* 0xB1A */ s16 unk_B1A;
    /* 0xB1C */ char unk_B1C[0x2];
    /* 0xB1E */ s16 unk_B1E;
    /* 0xB20 */ char unk_B20[0x14];
    /* 0xB34 */ s16 unk_B34;
} Unk2C718C;

extern "C" {

void FUN_002c718c(Unk2C718C* self, PlayState* play) {
    if (FUN_004ab850(&self->skelAnime) > 10.0f) {
        Math_ScaledStepToS(&self->unk_B34, self->unk_B1A, 0x800);
    }
    if (self->unk_B16) {
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)13, -2.0f);
        self->skelAnime.unk_89 = 0;
        self->actor.speed = 8.0f;
        self->unk_B1E = 150;
        self->actor.world.rot.y = self->unk_B34;
        self->unk_B1A = self->actor.yawTowardsPlayer + 0x8000;
        self->actionFunc = (Unk2C718CActionFunc)FUN_0027b74c;
    }
}
}
