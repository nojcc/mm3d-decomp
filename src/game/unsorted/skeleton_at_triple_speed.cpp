/* armcc 5.04 b82 matched TU. */
/* FUN_00389de0 (0x389DE0): makes the skeleton, three times as fast, and sets the draw function. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk389DE0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x8];
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ char unk_290[0x6C];
    /* 0x2FC */ SkelJoint jointTable[7];
    /* 0x468 */ char unk_468[0x30C];
    /* 0x774 */ SkelJoint morphTable[1];
} Unk389DE0;

extern "C" {

void FUN_00389de0(Unk389DE0* self, PlayState* play) {
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 3, (s32)self->jointTable, (s32)self->morphTable, 15);
    self->skelAnime.playSpeed = 3.0f;
    self->skelAnime.unk_89 = 1;
    self->actor.draw = (ActorFunc)FUN_0054603c;
    self->unk_28C = 0;
}
}
