/* armcc 5.04 b82 matched TU. */
/* FUN_0047db60 (0x47DB60): sets the frames of its eyes and mouth and draws the skeleton. Written from the game's code.
 */
#include "global.h"

typedef struct Unk47DB60 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x5B0];
    /* 0x834 */ FaceAnimations faceAnims;
    /* 0xA24 */ char unk_A24[0x2E];
    /* 0xA52 */ s16 faceIndex;
} Unk47DB60;

extern "C" {

void FUN_0047db60(Unk47DB60* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->faceIndex);
    self->faceAnims.FUN_0021b124(1, self->faceIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004274a4, NULL, &self->actor, 0);
}
}
