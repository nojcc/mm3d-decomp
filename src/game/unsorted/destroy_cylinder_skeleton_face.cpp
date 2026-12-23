/* armcc 5.04 b82 matched TU. */
/* FUN_002e080c (0x2E080C): frees the cylinder, the skeleton, six models and the face animations. FUN_0031efc4
 * (0x31EFC4): frees the cylinder, the skeleton, the face animations and a model. FUN_00321cdc (0x321CDC): frees two
 * cylinders, an effect, the face animations, the skeleton and a model. FUN_00325060 (0x325060): clears a week event
 * and frees the cylinder, the face animations and the skeleton. FUN_0032a700 (0x32A700): frees the face animations,
 * the skeleton and the cylinder, then hands a part to FUN_004c2270. FUN_00395b58 (0x395B58): frees the cylinder, the
 * skeleton and a model. FUN_003ca488 (0x3CA488): clears a week event unless a flag is set, and frees the cylinder,
 * the skeleton and the face animations. FUN_0045a6d0 (0x45A6D0): frees the cylinder, clears a week event and frees
 * the skeleton and the face animations. FUN_0045b1f0 (0x45B1F0): frees the cylinder, the skeleton, a model and the
 * face animations. FUN_0047db1c (0x47DB1C): frees the cylinder, the skeleton, a model and the face animations.
 * FUN_00327010 (0x327010): frees the cylinder of one kind, two skeletons, a model and two sets of face animations.
 * FUN_003ce078 (0x3CE078): frees the cylinder of one kind, the skeleton and the face animations. FUN_001ef690
 * (0x1EF690): frees the skeleton, four cylinders and an effect. FUN_002033c0 (0x2033C0): frees the skeleton, the
 * face animations, two cylinders and a sphere collider. FUN_0048e74c (0x48E74C): frees two cylinders, the face
 * animations, the skeleton and three models. Written from the game's code. */
#include "global.h"

typedef struct Unk2E080C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x680];
    /* 0x904 */ void* models[6];
    /* 0x91C */ FaceAnimations faceAnims;
    /* 0xB0C */ char unk_B0C[0x8];
    /* 0xB14 */ ColliderCylinder collider;
} Unk2E080C;

typedef struct Unk31EFC4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x478];
    /* 0x6FC */ FaceAnimations faceAnims;
    /* 0x8EC */ void* model;
    /* 0x8F0 */ char unk_8F0[0x4];
    /* 0x8F4 */ ColliderCylinder collider;
} Unk31EFC4;

typedef struct Unk321CDC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x7B8];
    /* 0xA3C */ void* model;
    /* 0xA40 */ char unk_A40[0xC];
    /* 0xA4C */ FaceAnimations faceAnims;
    /* 0xC3C */ char unk_C3C[0x4];
    /* 0xC40 */ ColliderCylinder collider1;
    /* 0xC98 */ ColliderCylinder collider2;
    /* 0xCF0 */ char unk_CF0[0x298];
    /* 0xF88 */ s32 effectIndex;
} Unk321CDC;

typedef struct Unk325060 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ FaceAnimations faceAnims;
    /* 0x474 */ ColliderCylinder collider;
} Unk325060;

typedef struct Unk32A700 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x8];
    /* 0x0200 */ SkelAnime skelAnime;
    /* 0x028C */ char unk_028C[0xA90];
    /* 0x0D1C */ FaceAnimations faceAnims;
    /* 0x0F0C */ ColliderCylinder collider;
    /* 0x0F64 */ char unk_0F64[0x110];
    /* 0x1074 */ void* models[4];
} Unk32A700;

typedef struct Unk395B58 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ void* model;
    /* 0xAA8 */ char unk_AA8[0x48];
    /* 0xAF0 */ ColliderCylinder collider;
} Unk395B58;

typedef struct Unk3CA488 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x6E8];
    /* 0x970 */ FaceAnimations faceAnims;
    /* 0xB60 */ ColliderCylinder collider;
    /* 0xBB8 */ char unk_BB8[0x3A];
    /* 0xBF2 */ u8 flags;
} Unk3CA488;

typedef struct Unk45A6D0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x6CC];
    /* 0x9A8 */ FaceAnimations faceAnims;
} Unk45A6D0;

typedef struct Unk45B1F0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3A8];
    /* 0x62C */ void* model;
    /* 0x630 */ FaceAnimations faceAnims;
    /* 0x820 */ char unk_820[0x38];
    /* 0x858 */ ColliderCylinder collider;
} Unk45B1F0;

typedef struct Unk47DB1C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ void* model;
    /* 0x28C */ char unk_28C[0x3A8];
    /* 0x634 */ FaceAnimations faceAnims;
    /* 0x824 */ char unk_824[0x38];
    /* 0x85C */ ColliderCylinder collider;
} Unk47DB1C;

typedef struct Unk327010 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ ColliderCylinder collider;
    /* 0x0250 */ SkelAnime skelAnime1;
    /* 0x02DC */ char unk_02DC[0x820];
    /* 0x0AFC */ FaceAnimations faceAnims1;
    /* 0x0CEC */ SkelAnime skelAnime2;
    /* 0x0D78 */ char unk_0D78[0x478];
    /* 0x11F0 */ FaceAnimations faceAnims2;
    /* 0x13E0 */ char unk_13E0[0x4];
    /* 0x13E4 */ void* model;
} Unk327010;

typedef struct Unk3CE078 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x1A0];
    /* 0x424 */ FaceAnimations faceAnims;
    /* 0x614 */ ColliderCylinder collider;
} Unk3CE078;

typedef struct Unk1EF690 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x478];
    /* 0x6FC */ s32 effectIndex;
    /* 0x700 */ char unk_700[0x8];
    /* 0x708 */ ColliderCylinder collider1;
    /* 0x760 */ ColliderCylinder collider2;
    /* 0x7B8 */ ColliderCylinder collider3;
    /* 0x810 */ ColliderCylinder collider4;
} Unk1EF690;

typedef struct Unk2033C0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ SkelAnime skelAnime;
    /* 0x298 */ char unk_298[0xA2C];
    /* 0xCC4 */ FaceAnimations faceAnims;
    /* 0xEB4 */ char unk_EB4[0x10];
    /* 0xEC4 */ ColliderCylinder collider1;
    /* 0xF1C */ ColliderJntSph collider2;
} Unk2033C0;

typedef struct Unk48E74C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x618];
    /* 0x89C */ void* models[3];
    /* 0x8A8 */ FaceAnimations faceAnims;
    /* 0xA98 */ char unk_A98[0x8];
    /* 0xAA0 */ ColliderCylinder collider1;
    /* 0xAF8 */ ColliderCylinder collider2;
} Unk48E74C;

extern "C" {

void FUN_002e080c(Unk2E080C* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->models[0], &self->models[1], &self->models[2], &self->models[3], &self->models[4],
                 &self->models[5], NULL);
    self->faceAnims.Destroy();
}

void FUN_0031efc4(Unk31EFC4* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    self->faceAnims.Destroy();
    FUN_004d196c(self, &self->model, NULL);
}

void FUN_00321cdc(Unk321CDC* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    Effect_Destroy(play, self->effectIndex);
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
    func_0048E654(&self->model);
}

void FUN_00325060(Unk325060* self, PlayState* play) {
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(63, 0x01));
    Collider_DestroyCylinder(play, &self->collider);
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
}

void FUN_0032a700(Unk32A700* self, PlayState* play) {
    self->faceAnims.Destroy();
    FUN_00370a8c(&self->skelAnime, play);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004c2270(self, play, self->models);
}

void FUN_00395b58(Unk395B58* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    if (self->model != NULL) {
        FUN_004d196c(self, &self->model, NULL);
    }
}

void FUN_003ca488(Unk3CA488* self, PlayState* play) {
    if (!(self->flags & 0x20)) {
        CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(63, 0x01));
    }
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    self->faceAnims.Destroy();
}

void FUN_0045a6d0(Unk45A6D0* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(90, 0x20));
    FUN_001fd148(&self->skelAnime);
    self->faceAnims.Destroy();
}

void FUN_0045b1f0(Unk45B1F0* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->model, NULL);
    self->faceAnims.Destroy();
}

void FUN_0047db1c(Unk47DB1C* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->model, NULL);
    self->faceAnims.Destroy();
}

void FUN_00327010(Actor* thisx, PlayState* play) {
    Unk327010* self = (Unk327010*)thisx;
    s32 type = (thisx->params >> 7) & 0x1F;

    if (type != 30) {
        Collider_DestroyCylinder(play, &self->collider);
    }
    FUN_001fd148(&self->skelAnime1);
    FUN_001fd148(&self->skelAnime2);
    if (self->model != NULL) {
        func_0048E654(&self->model);
    }
    self->faceAnims1.Destroy();
    self->faceAnims2.Destroy();
}

void FUN_003ce078(Actor* thisx, PlayState* play) {
    Unk3CE078* self = (Unk3CE078*)thisx;
    s32 type = thisx->params & 0xF;

    if (type == 5) {
        Collider_DestroyCylinder(play, &self->collider);
    }
    FUN_001fd148(&self->skelAnime);
    self->faceAnims.Destroy();
}

void FUN_001ef690(Unk1EF690* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    Collider_DestroyCylinder(play, &self->collider3);
    Collider_DestroyCylinder(play, &self->collider4);
    FUN_001fd148(&self->skelAnime);
    Effect_Destroy(play, self->effectIndex);
}

void FUN_002033c0(Unk2033C0* self, PlayState* play) {
    FUN_001fd148(&self->skelAnime);
    self->faceAnims.Destroy();
    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyJntSph(play, &self->collider2);
}

void FUN_0048e74c(Unk48E74C* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
    func_0048E654(&self->models[0]);
    func_0048E654(&self->models[1]);
    func_0048E654(&self->models[2]);
}
}
