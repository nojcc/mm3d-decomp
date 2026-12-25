/* armcc 5.04 b82 matched TU. */
/* FUN_0038c788 (0x38C788): sets the frame of its eyes and draws the skeleton. FUN_0039938c (0x39938C): sets the
 * frame of its eyes and draws the skeleton. FUN_003994d4 (0x3994D4): sets the frame of its eyes and draws the
 * skeleton. FUN_003a6a1c (0x3A6A1C): sets the frame of its eyes and draws the skeleton. FUN_00422e14 (0x422E14):
 * sets the frame of its eyes and draws the skeleton. FUN_004cd03c (0x4CD03C): sets the frame of its eyes and draws
 * the skeleton. FUN_004e7734 (0x4E7734): sets the frame of its eyes and draws the skeleton. FUN_0049e240 (0x49E240):
 * sets the frame of its eyes and draws the skeleton. FUN_0038f340 (0x38F340): sets the frame of its eyes and draws
 * the skeleton. FUN_0035e2f0 (0x35E2F0): sets the frame of its eyes and draws the skeleton while a flag is set.
 * FUN_003ab3c8 (0x3AB3C8): sets the frame of its eyes and draws the skeleton. FUN_005485cc (0x5485CC): sets the
 * frame of its eyes and draws the skeleton. FUN_0049f960 (0x49F960): draws the skeleton, then sets the frame of its
 * eyes. Written from the game's code. */
#include "global.h"

typedef struct Unk38C788 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x8F0];
    /* 0xB74 */ FaceAnimations faceAnims;
    /* 0xD64 */ char unk_D64[0x1C];
    /* 0xD80 */ s32 eyeIndex;
} Unk38C788;

typedef struct Unk39938C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x60];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ char unk_2E4[0x618];
    /* 0x8FC */ FaceAnimations faceAnims;
    /* 0xAEC */ char unk_AEC[0x20];
    /* 0xB0C */ s16 eyeIndex;
} Unk39938C;

typedef struct Unk3994D4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x60];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ char unk_2E4[0x6E8];
    /* 0x9CC */ FaceAnimations faceAnims;
    /* 0xBBC */ s16 eyeIndex;
} Unk3994D4;

typedef struct Unk3A6A1C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x618];
    /* 0x8A0 */ FaceAnimations faceAnims;
    /* 0xA90 */ char unk_A90[0x84];
    /* 0xB14 */ s16 eyeIndex;
} Unk3A6A1C;

typedef struct Unk422E14 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x6E8];
    /* 0x970 */ FaceAnimations faceAnims;
    /* 0xB60 */ char unk_B60[0x5C];
    /* 0xBBC */ s16 eyeIndex;
} Unk422E14;

typedef struct Unk4CD03C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x628];
    /* 0x8AC */ FaceAnimations faceAnims;
    /* 0xA9C */ char unk_A9C[0x10];
    /* 0xAAC */ s16 eyeIndex;
} Unk4CD03C;

typedef struct Unk4E7734 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x6E8];
    /* 0x970 */ s16 eyeIndex;
    /* 0x972 */ char unk_972[0x76];
    /* 0x9E8 */ FaceAnimations faceAnims;
} Unk4E7734;

typedef struct Unk49E240 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x48];
    /* 0x324 */ s32 eyeIndex;
    /* 0x328 */ char unk_328[0x680];
    /* 0x9A8 */ FaceAnimations faceAnims;
} Unk49E240;

typedef struct Unk38F340 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB4];
    /* 0x2AC */ SkelAnime skelAnime;
    /* 0x338 */ char unk_338[0x618];
    /* 0x950 */ FaceAnimations faceAnims;
    /* 0xB40 */ char unk_B40[0x18];
    /* 0xB58 */ s16 eyeIndex;
} Unk38F340;

typedef struct Unk35E2F0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ FaceAnimations faceAnims;
    /* 0x478 */ char unk_478[0x138];
    /* 0x5B0 */ u8 unk_5B0;
    /* 0x5B1 */ char unk_5B1[0x8FD];
    /* 0xEAE */ s16 eyeIndex;
} Unk35E2F0;

typedef struct Unk3AB3C8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ FaceAnimations faceAnims;
    /* 0x4D0 */ char unk_4D0[0x56];
    /* 0x526 */ s16 eyeIndex;
} Unk3AB3C8;

typedef struct Unk5485CC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ SkelAnime skelAnime;
    /* 0x290 */ char unk_290[0xA90];
    /* 0xD20 */ FaceAnimations faceAnims;
    /* 0xF10 */ char unk_F10[0xE8];
    /* 0xFF8 */ s16 eyeIndex;
} Unk5485CC;

typedef struct Unk49F960 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3AC];
    /* 0x630 */ FaceAnimations faceAnims;
    /* 0x820 */ char unk_820[0xA];
    /* 0x82A */ s16 eyeIndex;
} Unk49F960;

extern "C" {

void FUN_0038c788(Unk38C788* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002eef60, FUN_002bba18, &self->actor, 0);
}

void FUN_0039938c(Unk39938C* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002ef654, FUN_002bbda0, &self->actor, 0);
}

void FUN_003994d4(Unk3994D4* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_002bbe94, &self->actor, 0);
}

void FUN_003a6a1c(Unk3A6A1C* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00535ca0, FUN_005345f0, &self->actor, 0);
}

void FUN_00422e14(Unk422E14* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00411ae4, FUN_003e263c, &self->actor, 0);
}

void FUN_004cd03c(Unk4CD03C* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0bf4, FUN_002bd4d4, &self->actor, 0);
}

void FUN_004e7734(Unk4E7734* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
}

void FUN_0049e240(Unk49E240* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002effd0,
                      (SkelAnimePostLimbDrawMtx)FUN_002bc998, &self->actor, 0);
}

void FUN_0038f340(Unk38F340* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002ef130, FUN_002bba3c, &self->actor, 0);
}

void FUN_0035e2f0(Actor* thisx, PlayState* play) {
    Unk35E2F0* self = (Unk35E2F0*)thisx;

    if (!self->unk_5B0) {
        return;
    }
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_005357b4, FUN_00533650, thisx, 0);
}

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after its first load.
void FUN_003ab3c8(Actor* thisx, PlayState* play) {
    Unk3AB3C8* self = (Unk3AB3C8*)thisx;

    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0e74, FUN_002bd5c8, &self->actor, 0);
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after its first load.
void FUN_005485cc(Actor* thisx, PlayState* play) {
    Unk5485CC* self = (Unk5485CC*)thisx;

    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002d6bc0, FUN_002d6838, &self->actor, 0);
}
#endif

void FUN_0049f960(Actor* thisx, PlayState* play) {
    Unk49F960* self = (Unk49F960*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
}
}
