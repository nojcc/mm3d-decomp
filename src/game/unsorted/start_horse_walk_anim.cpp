/* armcc 5.04 b82 matched TU. */
/* FUN_00464608 (0x464608): starts the horse's walking animation. Written from the game's code. */
#include "global.h"

typedef struct Unk464608 {
    /* 0x0000 */ char unk_0000[0x218];
    /* 0x0218 */ SkelAnime skel;
    /* 0x02A4 */ char unk_02A4[0xEBC];
    /* 0x1160 */ s32 unk_1160;
} Unk464608;

extern "C" {

void FUN_00464608(Unk464608* self, PlayState* play, CsCmdActorCue* cue) {
    FUN_0032d0f0(self, cue);
    self->unk_1160 = 4;
    FUN_0046bf8c(&self->skel, (AnimationHeader*)17, 1.0f, 0.0f, FUN_00240c08(&self->skel, (AnimationHeader*)17), 2,
                 -3.0f);
}
}
