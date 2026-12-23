/* armcc 5.04 b82 matched TU. */
/* FUN_00354ff0 (0x354FF0): sets the frames of its eyes and mouth and draws the skeleton. FUN_004ca9a4 (0x4CA9A4):
 * sets the frames of its eyes and mouth and draws the skeleton. FUN_0042eb84 (0x42EB84): sets the frames of its face
 * and draws the skeleton. Written from the game's code. */
#include "global.h"

typedef struct Unk354FF0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x5B0];
    /* 0x834 */ FaceAnimations faceAnims;
    /* 0xA24 */ char unk_A24[0x10];
    /* 0xA34 */ s16 eyeIndex;
} Unk354FF0;

typedef struct Unk4CA9A4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x5B0];
    /* 0x834 */ FaceAnimations faceAnims;
    /* 0xA24 */ char unk_A24[0x6];
    /* 0xA2A */ s16 eyeIndex;
} Unk4CA9A4;

typedef struct Unk42EB84 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x750];
    /* 0xA30 */ FaceAnimations faceAnims;
    /* 0xC20 */ char unk_C20[0x2C];
    /* 0xC4C */ s16 unk_C4C;
    /* 0xC4E */ s16 eyeIndex;
    /* 0xC50 */ s16 mouthIndex;
} Unk42EB84;

extern "C" {

void FUN_00354ff0(Actor* thisx, PlayState* play) {
    Unk354FF0* self = (Unk354FF0*)thisx;
    s32 mouthFrame = 0;

    if (self->eyeIndex < 3) {
        mouthFrame = self->eyeIndex;
    }
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b124(1, mouthFrame);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_0031f05c, NULL, thisx, 0);
}

void FUN_004ca9a4(Actor* thisx, PlayState* play) {
    Unk4CA9A4* self = (Unk4CA9A4*)thisx;
    s32 mouthFrame = 0;

    if (self->eyeIndex < 3) {
        mouthFrame = self->eyeIndex;
    }
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b124(1, mouthFrame);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, NULL, thisx, 0);
}

void FUN_0042eb84(Unk42EB84* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b124(1, self->mouthIndex);
    self->faceAnims.FUN_0021b124(2, self->unk_C4C);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f08a4, FUN_002bcff4, &self->actor, 0);
}
}
