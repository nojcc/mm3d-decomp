/* armcc 5.04 b82 matched TU. */
/* FUN_00422838 (0x422838): frees its cylinder, face, two skeletons and ten models. FUN_00463468 (0x463468): frees
 * its spheres, skeleton, a model if it has one and six more. FUN_00398494 (0x398494): frees its two cylinders,
 * spheres, skeleton and twenty models. FUN_00326040 (0x326040): frees its cylinder if it has one, twenty models and
 * its skeleton. FUN_002e8844 (0x2E8844): frees its cylinder, ten models and skeleton. FUN_003cd1c0 (0x3CD1C0): frees
 * its cylinder, skeleton, fifty models and one more. FUN_003ffcb4 (0x3FFCB4): frees its cylinder, skeleton and four
 * models. FUN_004eaf34 (0x4EAF34): frees its cylinder, skeleton and the models it has. FUN_002da8f8 (0x2DA8F8):
 * frees its cylinder, skeleton, face and models. FUN_0032e860 (0x32E860): frees all it made, and stops its sounds.
 * FUN_002df27c (0x2DF27C): frees its cylinders, trail, models, face and skeleton. Written from the game's code. */
#include "global.h"

struct Unk422838 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x478];
    /* 0x6FC */ SkelAnime skelAnime2;
    /* 0x788 */ char unk_788[0x138];
    /* 0x8C0 */ void* models[10];
    /* 0x8E8 */ FaceAnimations face;
    /* 0xAD8 */ char unk_AD8[0x208];
    /* 0xCE0 */ ColliderCylinder collider;
};

struct Unk463468 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x680];
    /* 0x904 */ void* model;
    /* 0x908 */ void* models[6];
    /* 0x920 */ char unk_920[0x20];
    /* 0x940 */ ColliderJntSph collider;
};

struct Unk398494 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x208];
    /* 0x48C */ void* models[20];
    /* 0x4DC */ char unk_4DC[0x3C];
    /* 0x518 */ ColliderCylinder collider1;
    /* 0x570 */ ColliderCylinder collider2;
    /* 0x5C8 */ ColliderJntSph collider3;
};

struct Unk326040 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3A8];
    /* 0x62C */ void* models[20];
    /* 0x67C */ char unk_67C[0x56];
    /* 0x6D2 */ u16 noCollider;
    /* 0x6D4 */ char unk_6D4[0x70];
    /* 0x744 */ ColliderCylinder collider;
};

struct Unk2E8844 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ char unk_2E0[0x5C8];
    /* 0x8A8 */ void* models[10];
};

struct Unk3CD1C0 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ char unk_0284[0x820];
    /* 0x0AA4 */ void* models[50];
    /* 0x0B6C */ void* model;
    /* 0x0B70 */ char unk_0B70[0xB28];
    /* 0x1698 */ ColliderCylinder collider;
};

struct Unk3FFCB4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xC];
    /* 0x290 */ ColliderCylinder collider;
    /* 0x2E8 */ char unk_2E8[0x9F4];
    /* 0xCDC */ void* models[4];
};

struct Unk4EAF34 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x410];
    /* 0x694 */ void* models[16];
    /* 0x6D4 */ char unk_6D4[0x4];
    /* 0x6D8 */ ColliderCylinder collider;
};

struct Unk2DA8F8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ FaceAnimations face;
    /* 0x47C */ void* models[5];
    /* 0x490 */ void* model;
    /* 0x494 */ ColliderCylinder collider;
    /* 0x4EC */ char unk_4EC[0x6FC];
    /* 0xBE8 */ u8 flags; // bit 1: it made no face
};

struct Unk32E860Models {
    void* models[4];
};

struct Unk32E860 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ SkelAnime skelAnime;
    /* 0x29C */ char unk_29C[0x958];
    /* 0xBF4 */ Unk32E860Models sets[3];
    /* 0xC24 */ void* model;
    /* 0xC28 */ FaceAnimations face;
    /* 0xE18 */ char unk_E18[0x80];
    /* 0xE98 */ Vec3f sfxPos[3];
    /* 0xEBC */ char unk_EBC[0xD4];
    /* 0xF90 */ ColliderCylinder collider1;
    /* 0xFE8 */ ColliderCylinder collider2;
};

struct Unk2DF27C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x4];
    /* 0x01FC */ SkelAnime skelAnime;
    /* 0x0288 */ FaceAnimations face;
    /* 0x0478 */ void* model1;
    /* 0x047C */ void* models[32];
    /* 0x04FC */ void* model2;
    /* 0x0500 */ char unk_0500[0x10];
    /* 0x0510 */ ColliderCylinder collider1;
    /* 0x0568 */ ColliderCylinder collider2;
    /* 0x05C0 */ ColliderCylinder collider3;
    /* 0x0618 */ char unk_0618[0x850];
    /* 0x0E68 */ s32 effectIndex;
    /* 0x0E6C */ char unk_0E6C[0x78C];
    /* 0x15F8 */ void* model3;
};

extern "C" {

void FUN_00422838(Unk422838* self, PlayState* play) {
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    self->face.Destroy();
    FUN_001fd148(&self->skelAnime);
    FUN_001fd148(&self->skelAnime2);
    for (i = 0; i < 10; i++) {
        FUN_00208e4c(&self->models[i]);
    }
}

void FUN_00463468(Unk463468* self, PlayState* play) {
    s32 i;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    if (self->model != NULL) {
        func_0048E654(&self->model);
    }
    for (i = 0; i < 6; i++) {
        func_0048E654(&self->models[i]);
    }
}

void FUN_00398494(Unk398494* self, PlayState* play) {
    s32 i;

    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    Collider_DestroyJntSph(play, &self->collider3);
    FUN_001fd148(&self->skelAnime);
    for (i = 0; i < 20; i++) {
        FUN_00208e4c(&self->models[i]);
    }
}

void FUN_00326040(Actor* thisx, PlayState* play) {
    Unk326040* self = (Unk326040*)thisx;
    s32 i;

    if (self->noCollider == 0) {
        Collider_DestroyCylinder(play, &self->collider);
    }
    for (i = 0; i < 20; i++) {
        func_0048E654(&self->models[i]);
    }
    FUN_001fd148(&self->skelAnime);
}

void FUN_002e8844(Actor* thisx, PlayState* play) {
    Unk2E8844* self = (Unk2E8844*)thisx;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    for (i = 0; i < 10; i++) {
        FUN_00208e4c(&self->models[i]);
    }
    FUN_001fd148(&self->skelAnime);
}

void FUN_003cd1c0(Actor* thisx, PlayState* play) {
    Unk3CD1C0* self = (Unk3CD1C0*)thisx;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    for (i = 0; i < 50; i++) {
        FUN_00208e4c(&self->models[i]);
    }
    FUN_004d196c(thisx, &self->model, NULL);
}

void FUN_003ffcb4(Unk3FFCB4* self, PlayState* play) {
    void** models;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    models = self->models;
    for (i = 0; i < 4; i++) {
        FUN_00208e4c(&models[i]);
    }
}

void FUN_004eaf34(Actor* thisx, PlayState* play) {
    Unk4EAF34* self = (Unk4EAF34*)thisx;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    for (i = 0; i < 16; i++) {
        if (self->models[i] != NULL) {
            FUN_004d196c(thisx, &self->models[i], NULL);
        }
    }
}

void FUN_002da8f8(Actor* thisx, PlayState* play) {
    Unk2DA8F8* self = (Unk2DA8F8*)thisx;
    s32 i;

    if (gCommonData.entrance != 0x8E10) {
        gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
    }
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    if (!(self->flags & 2)) {
        self->face.Destroy();
    }
    for (i = 0; i < 5; i++) {
        FUN_004d196c(thisx, &self->models[i], NULL);
    }
    FUN_004d196c(thisx, &self->model, NULL);
}

void FUN_0032e860(Unk32E860* self, PlayState* play) {
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    for (i = 0; i < 3; i++) {
        AudioSfx_StopByPos(&self->sfxPos[i]);
    }
    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    FUN_001fd148(&self->skelAnime);
    self->face.Destroy();
    for (i = 0; i < 3; i++) {
        func_0048E654(&self->sets[i].models[0]);
        func_0048E654(&self->sets[i].models[1]);
        func_0048E654(&self->sets[i].models[2]);
        func_0048E654(&self->sets[i].models[3]);
    }
    FUN_00208e4c(&self->model);
}

void FUN_002df27c(Unk2DF27C* self, PlayState* play) {
    u32 i;

    Collider_DestroyCylinder(play, &self->collider2);
    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider3);
    Effect_Destroy(play, self->effectIndex);
    if (self->model3 != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model3);
        self->model3 = NULL;
    }
    self->face.Destroy();
    FUN_001fd148(&self->skelAnime);
    FUN_003e2d88(self->model2);
    FUN_003e2d88(self->model1);
    for (i = 0; i < 32; i++) {
        FUN_003e2d88(self->models[i]);
    }
}
}
