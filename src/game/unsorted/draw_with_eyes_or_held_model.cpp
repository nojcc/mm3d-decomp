/* armcc 5.04 b82 matched TU. */
/* FUN_003ad81c (0x3AD81C): draws itself with its eyes, and fades in or out. FUN_00482e58 (0x482E58): draws itself
 * with its eyes, by the player's form. FUN_0039cfd4 (0x39CFD4): draws itself, holding one of two things.
 * FUN_003a863c (0x3A863C): draws itself, with or without what it holds. Written from the game's code. */
#include "global.h"

struct Unk3AD81C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x8E0];
    /* 0xB68 */ FaceAnimations face;
    /* 0xD58 */ char unk_D58[0x20];
    /* 0xD78 */ s16 eyeIndex;
    /* 0xD7A */ char unk_D7A[0x8];
    /* 0xD82 */ u16 state; // 2 while it fades out
};

static inline void DrawFace(FaceAnimations* face, s32 frame, PlayState* play) {
    face->FUN_0021b124(0, frame);
    face->FUN_0021b098(play);
}

struct Unk482E58 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x958];
    /* 0xBDC */ FaceAnimations face;
    /* 0xDCC */ char unk_DCC[0x4];
    /* 0xDD0 */ u8 eyeIndex;
};

struct Unk39CFD4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x618];
    /* 0x89C */ FaceAnimations face;
    /* 0xA8C */ char unk_A8C[0x4];
    /* 0xA90 */ u8 held;
    /* 0xA91 */ char unk_A91[0x1];
    /* 0xA92 */ u8 eyeIndex;
    /* 0xA93 */ u8 mouthIndex;
};

struct Unk3A863C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x5C];
    /* 0x2E4 */ u8 isDrawn;
    /* 0x2E5 */ char unk_2E5[0x7A5];
    /* 0xA8A */ s16 eyeIndex;
    /* 0xA8C */ char unk_A8C[0xC];
    /* 0xA98 */ s32 action;
    /* 0xA9C */ char unk_A9C[0xC];
    /* 0xAA8 */ FaceAnimations face;
};

extern "C" {

void FUN_003ad81c(Unk3AD81C* self, PlayState* play) {
    s16 alpha;

    DrawFace(&self->face, self->eyeIndex, play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_0026b51c,
                      (SkelAnimePostLimbDrawMtx)FUN_00247944, &self->actor, 0);
    alpha = self->actor.shape.shadowAlpha;
    if (self->state == 2) {
        Math_ApproachS(&alpha, 0, 2, 20);
    } else {
        Math_ApproachS(&alpha, 255, 2, 20);
    }
    self->actor.shape.shadowAlpha = alpha;
}

void FUN_00482e58(Actor* thisx, PlayState* play) {
    Unk482E58* self = (Unk482E58*)thisx;
    FaceAnimations* face = &self->face;

    if (GET_PLAYER_FORM == PLAYER_FORM_DEKU || GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
        face->FUN_0021b124(0, D_00625264[self->eyeIndex]);
    } else {
        face->FUN_0021b124(0, D_00625254[self->eyeIndex]);
    }
    face->FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_003c2d50, (SkelAnimePostLimbDrawMtx)FUN_003c2e1c,
                      thisx, 0);
}

void FUN_0039cfd4(Actor* thisx, PlayState* play) {
    Unk39CFD4* self = (Unk39CFD4*)thisx;

    switch (self->held & 1) {
        case 0:
            FUN_0021aa14(self->skelAnime.model, 2);
            FUN_0021aa04(self->skelAnime.model, 3);
            break;
        default:
            FUN_0021aa04(self->skelAnime.model, 2);
            FUN_0021aa14(self->skelAnime.model, 3);
            break;
    }
    self->face.FUN_0021b124(0, self->eyeIndex);
    self->face.FUN_0021b124(1, self->mouthIndex);
    self->face.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, (SkelAnimePostLimbDrawMtx)FUN_002bc9bc, thisx, 0);
}

void FUN_003a863c(Actor* thisx, PlayState* play) {
    Unk3A863C* self = (Unk3A863C*)thisx;
    u8 eyeFrames[4] = { 0, 1, 2, 1 };

    if (self->isDrawn) {
        if (self->action == 1 || self->action == 3 || self->action == 5 || self->action == 4) {
            FUN_0021aa14(self->skelAnime.model, 3);
        } else {
            FUN_0021aa04(self->skelAnime.model, 3);
        }
        DrawFace(&self->face, eyeFrames[self->eyeIndex], play);
        SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_0053603c,
                          (SkelAnimePostLimbDrawMtx)FUN_00534804, thisx, 0);
    }
}
}
