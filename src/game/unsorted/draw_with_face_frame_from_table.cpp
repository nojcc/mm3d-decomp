/* armcc 5.04 b82 matched TU. */
/* FUN_0034ef64 (0x34EF64): sets the frames of the face animations and draws the skeleton. FUN_0039add0 (0x39ADD0):
 * sets the frame of its eyes from a table and draws the skeleton. FUN_00396470 (0x396470): sets the frame of its
 * eyes from a table and draws the skeleton. FUN_0039ff14 (0x39FF14): sets the frame of its mouth from a table and
 * draws the skeleton. FUN_00396ae0 (0x396AE0): sets the frame of its eyes from a table and draws the skeleton while
 * a flag is set. FUN_004a4744 (0x4A4744): sets the frame of its eyes from a table and draws the skeleton. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk34EF64 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x6B0];
    /* 0x934 */ s16 eyeIndex;
    /* 0x936 */ char unk_936[0x1A];
    /* 0x950 */ FaceAnimations faceAnims;
} Unk34EF64;

typedef struct Unk39ADD0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x758];
    /* 0xA34 */ FaceAnimations faceAnims;
    /* 0xC24 */ char unk_C24[0xC];
    /* 0xC30 */ s16 eyeIndex;
} Unk39ADD0;

typedef struct Unk396470 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x68];
    /* 0x2F0 */ FaceAnimations faceAnims;
    /* 0x4E0 */ char unk_4E0[0x12];
    /* 0x4F2 */ s16 eyeIndex;
} Unk396470;

typedef struct Unk39FF14 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ FaceAnimations faceAnims;
    /* 0x474 */ char unk_474[0x60];
    /* 0x4D4 */ s32 mouthIndex;
} Unk39FF14;

typedef struct Unk396AE0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA98];
    /* 0xD1C */ FaceAnimations faceAnims;
    /* 0xF0C */ u16 flags;
    /* 0xF0E */ char unk_F0E[0x10];
    /* 0xF1E */ s16 eyeIndex;
} Unk396AE0;

typedef struct Unk4A4744 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x966];
    /* 0xBEA */ u8 eyeIndex;
    /* 0xBEC */ FaceAnimations faceAnims;
} Unk4A4744;

extern "C" {

void FUN_0034ef64(Unk34EF64* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, D_00668C90[self->eyeIndex]);
    self->faceAnims.FUN_0021b124(1, D_00668C90[0]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_005319bc, &self->actor, 0);
}

void FUN_0039add0(Actor* thisx, PlayState* play) {
    Unk39ADD0* self = (Unk39ADD0*)thisx;

    self->faceAnims.FUN_0021b124(0, D_00678C04[self->eyeIndex]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_002efb68, (SkelAnimePostLimbDrawMtx)FUN_002bc4a4,
                      thisx, 0);
}

void FUN_00396470(Actor* thisx, PlayState* play) {
    Unk396470* self = (Unk396470*)thisx;

    self->faceAnims.FUN_0021b124(0, D_00624480[self->eyeIndex]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_005354f4, NULL, thisx, 0);
}

void FUN_0039ff14(Actor* thisx, PlayState* play) {
    Unk39FF14* self = (Unk39FF14*)thisx;

    self->faceAnims.FUN_0021b124(1, D_0067D5A0[self->mouthIndex]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_003250a4, FUN_00325250, &self->actor, 0);
}

void FUN_00396ae0(Actor* thisx, PlayState* play) {
    Unk396AE0* self = (Unk396AE0*)thisx;

    if (self->flags & 0x100) {
        self->faceAnims.FUN_0021b124(0, D_006244B0[self->eyeIndex]);
        self->faceAnims.FUN_0021b098(play);
        SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, FUN_00536e60, thisx, 0);
    }
}

void FUN_004a4744(Actor* thisx, PlayState* play) {
    Unk4A4744* self = (Unk4A4744*)thisx;

    self->faceAnims.FUN_0021b124(0, D_006825B0[self->eyeIndex]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_003ed100, FUN_003ed1cc, &self->actor, 0);
}
}
