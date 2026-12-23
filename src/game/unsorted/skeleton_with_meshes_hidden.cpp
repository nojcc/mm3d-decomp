/* armcc 5.04 b82 matched TU. */
/* FUN_0038fe54 (0x38FE54): shows or hides a part of the model, sets the frame of its eyes and draws the skeleton.
 * FUN_003996f8 (0x3996F8): sets the frame of its eyes, hides three parts of the model and draws the skeleton.
 * FUN_00432eac (0x432EAC): shows one part of the model and hides another, sets the frame of its eyes and draws the
 * skeleton. FUN_004dab74 (0x4DAB74): shows the part of the model for its state, with its color, and draws the
 * skeleton. Written from the game's code. */
#include "global.h"

typedef struct Unk38FE54 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x8F4];
    /* 0xB7C */ FaceAnimations faceAnims;
    /* 0xD6C */ char unk_D6C[0x80];
    /* 0xDEC */ s32 eyeIndex;
    /* 0xDF0 */ char unk_DF0[0x18];
    /* 0xE08 */ s16 unk_E08;
} Unk38FE54;

typedef struct Unk3996F8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x60];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ char unk_2E4[0x820];
    /* 0xB04 */ FaceAnimations faceAnims;
    /* 0xCF4 */ s16 eyeIndex;
} Unk3996F8;

typedef struct Unk432EAC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xA94];
    /* 0xD1C */ FaceAnimations faceAnims;
    /* 0xF0C */ char unk_F0C[0x8C];
    /* 0xF98 */ s16 eyeIndex;
} Unk432EAC;

typedef struct Unk4DAB74 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x6A2];
    /* 0x92A */ u8 unk_92A;
    /* 0x92C */ f32 color[4];
} Unk4DAB74;

extern "C" {

void FUN_0038fe54(Actor* thisx, PlayState* play) {
    Unk38FE54* self = (Unk38FE54*)thisx;

    FUN_0021aa04(self->skelAnime.model, 0);
    if (self->unk_E08 != 0 && self->unk_E08 != 4 && self->unk_E08 != 5) {
        FUN_0021aa14(self->skelAnime.model, 0);
    }
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_00452490, FUN_00452720, thisx, 0);
}

void FUN_003996f8(Unk3996F8* self, PlayState* play) {
    Model* model;

    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    model = self->skelAnime.model;
    FUN_0021aa14(model, 3);
    FUN_0021aa14(model, 4);
    FUN_0021aa14(model, 5);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002ef854, FUN_002bbf18, &self->actor, 0);
}

void FUN_00432eac(Unk432EAC* self, PlayState* play) {
    FUN_0021aa04(self->skelAnime.model, 4);
    FUN_0021aa14(self->skelAnime.model, 2);
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002b28cc, FUN_002b23c0, &self->actor, 0);
}

void FUN_004dab74(Unk4DAB74* self, PlayState* play) {
    if (self->unk_92A != 0) {
        FUN_002c0dd8(&self->skelAnime, 3, 0, (Color_RGBAf*)self->color, 0);
        FUN_0021aa14(self->skelAnime.model, 3);
        FUN_0021aa04(self->skelAnime.model, 2);
    } else {
        FUN_0021aa04(self->skelAnime.model, 3);
        FUN_0021aa14(self->skelAnime.model, 2);
    }
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004bbbdc, FUN_004ccd10, &self->actor, 0);
}
}
