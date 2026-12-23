/* armcc 5.04 b82 matched TU. */
/* FUN_0042cef0 (0x42CEF0): draws a second model after a week event, sets the frames of its face and draws the skeleton.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk42CEF0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ FaceAnimations faceAnims;
    /* 0x478 */ void* model;
    /* 0x47C */ char unk_47C[0x9DC];
    /* 0xE58 */ u16 unk_E58;
    /* 0xE5A */ char unk_E5A[0x6];
    /* 0xE60 */ s16 mouthIndex;
    /* 0xE62 */ s16 eyeIndex;
} Unk42CEF0;

extern "C" {

void FUN_0042cef0(Actor* thisx, PlayState* play) {
    Unk42CEF0* self = (Unk42CEF0*)thisx;

    if (self->unk_E58 == 1 && CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(22, 0x01)) && self->model != NULL) {
        FUN_001fe898(self->model, &thisx->modelMtx);
        FUN_0020a8b8(FUN_001eea40(), self->model, 0);
    }
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b124(1, self->mouthIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_002f026c, (SkelAnimePostLimbDrawMtx)FUN_002bcc60,
                      thisx, 0);
}
}
