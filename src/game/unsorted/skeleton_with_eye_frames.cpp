/* armcc 5.04 b82 matched TU. */
/* FUN_0034f32c (0x34F32C): sets the frames of its eyes from a table and draws the skeleton. FUN_003500f4 (0x3500F4):
 * draws the skeleton with the frames of its eyes and mouth while its byte at +0x2E8 is set. FUN_0038f244 (0x38F244):
 * sets the frames of its eyes and mouth from two tables and draws the skeleton. FUN_003b9e44 (0x3B9E44): hides a
 * part of the model, sets the frame of its eyes from a table and draws the skeleton. FUN_00399ec4 (0x399EC4): sets
 * the frame of its eyes and draws the skeleton while it is in view or its byte at +0xCB0 is 1. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk34F32C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ FaceAnimations faceAnims;
    /* 0xC94 */ char unk_C94[0x38];
    /* 0xCCC */ s16 eyeIndex;
} Unk34F32C;

typedef struct Unk3500F4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x60];
    /* 0x2E8 */ u8 unk_2E8;
    /* 0x2E9 */ char unk_2E9[0x6D1];
    /* 0x9BA */ s16 eyeIndex;
    /* 0x9BC */ s16 mouthIndex;
    /* 0x9BE */ char unk_9BE[0x6];
    /* 0x9C4 */ FaceAnimations faceAnims;
} Unk3500F4;

typedef struct Unk38F244 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ FaceAnimations faceAnims;
    /* 0xC94 */ char unk_C94[0x42];
    /* 0xCD6 */ s16 eyeIndex;
    /* 0xCD8 */ char unk_CD8[0x10];
    /* 0xCE8 */ s16 mouthIndex;
} Unk38F244;

typedef struct Unk3B9E44 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x802];
    /* 0xA8A */ s16 eyeIndex;
    /* 0xA8C */ char unk_A8C[0x1C];
    /* 0xAA8 */ FaceAnimations faceAnims;
} Unk3B9E44;

typedef struct Unk399EC4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x7B8];
    /* 0xA94 */ FaceAnimations faceAnims;
    /* 0xC84 */ char unk_C84[0x26];
    /* 0xCAA */ s16 eyeIndex;
    /* 0xCAC */ char unk_CAC[0x4];
    /* 0xCB0 */ s8 unk_CB0;
} Unk399EC4;

extern "C" {

void FUN_0034f32c(Actor* thisx, PlayState* play) {
    Unk34F32C* self = (Unk34F32C*)thisx;

    self->faceAnims.FUN_0021b124(0, D_00622B08[self->eyeIndex]);
    self->faceAnims.FUN_0021b124(1, 0);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_00531d20, &self->actor, 0);
}

void FUN_003500f4(Actor* thisx, PlayState* play) {
    Unk3500F4* self = (Unk3500F4*)thisx;

    if (self->unk_2E8 != 0) {
        self->faceAnims.FUN_0021b124(0, D_00623FC4[self->eyeIndex]);
        self->faceAnims.FUN_0021b124(1, self->mouthIndex);
        self->faceAnims.FUN_0021b098(play);
        SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, FUN_00532150, thisx, 0);
    }
}

void FUN_0038f244(Unk38F244* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, D_00624068[self->eyeIndex]);
    self->faceAnims.FUN_0021b124(1, D_00624048[self->mouthIndex]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_00536b68, &self->actor, 0);
}

void FUN_003b9e44(Unk3B9E44* self, PlayState* play) {
    u8 eyeFrames[] = { 0, 1, 2, 1 };

    FUN_0021aa14(self->skelAnime.model, 3);
    self->faceAnims.FUN_0021b124(0, eyeFrames[self->eyeIndex]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_0053603c, FUN_00534804, &self->actor, 0);
}

void FUN_00399ec4(Actor* thisx, PlayState* play) {
    Unk399EC4* self = (Unk399EC4*)thisx;

    if ((thisx->flags & 0x80) || self->unk_CB0 == 1) {
        self->faceAnims.FUN_0021b124(0, self->eyeIndex);
        self->faceAnims.FUN_0021b098(play);
        SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_002ef9e8, FUN_002bc1b8, thisx, 0);
    }
}
}
