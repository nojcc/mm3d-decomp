/* armcc 5.04 b82 matched TU. */
/* FUN_003dada4 (0x3DADA4): starts the horse's stopping animation. Written from the game's code. */
#include "global.h"

typedef struct Unk3DADA4 {
    /* 0x0000 */ char unk_0000[0x218];
    /* 0x0218 */ SkelAnime skel;
    /* 0x02A4 */ char unk_02A4[0xEBC];
    /* 0x1160 */ s32 unk_1160;
} Unk3DADA4;

extern "C" {

void FUN_003dada4(Unk3DADA4* self, PlayState* play, CsCmdActorCue* cue) {
    FUN_0032d0f0(self, cue);
    self->unk_1160 = 2;
    FUN_0046bf8c(&self->skel, (AnimationHeader*)16, 0.0f, 0.0f, FUN_00240c08(&self->skel, (AnimationHeader*)16), 2,
                 0.0f);
}
}
