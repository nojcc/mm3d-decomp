/* armcc 5.04 b82 matched TU. */
/* FUN_004d9dac (0x4D9DAC): sets the frames of its eyes and mouth and draws the skeleton. FUN_004d9e1c (0x4D9E1C):
 * sets the frames of its eyes and mouth and draws the skeleton. Written from the game's code. */
#include "global.h"

typedef struct Unk4D9DAC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xA28];
    /* 0xCB0 */ FaceAnimations faceAnims;
    /* 0xEA0 */ char unk_EA0[0xA3];
    /* 0xF43 */ s8 eyeIndex;
    /* 0xF44 */ char unk_F44[0xF];
    /* 0xF53 */ s8 mouthIndex;
} Unk4D9DAC;

extern "C" {

void FUN_004d9dac(Unk4D9DAC* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b124(1, self->mouthIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004c31c4,
                      (SkelAnimePostLimbDrawMtx)FUN_004acd0c, &self->actor, 0);
}

void FUN_004d9e1c(Unk4D9DAC* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b124(1, self->mouthIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004c328c, FUN_004acd30, &self->actor, 0);
}
}
