/* armcc 5.04 b82 matched TU. */
/* FUN_00362780 (0x362780): destroys the collider and frees the model, or both when it draws with FUN_004cb21c.
 * FUN_0039dc80 (0x39DC80): destroys the collider when it has one, frees the model and the ten at +0x298.
 * FUN_003b0e60 (0x3B0E60): destroys the three colliders and frees the model. FUN_003b1ea0 (0x3B1EA0): deletes the
 * collision and the collider and, unless its kind is 2, frees the three models. FUN_003b1fe8 (0x3B1FE8): deletes the
 * collision and the two colliders and frees the four models. FUN_003c3d48 (0x3C3D48): clears flag 0x2000 of its
 * other actor, destroys the collider and frees the two models. FUN_004094b4 (0x4094B4): frees each of its two models
 * when there is one. FUN_0044d874 (0x44D874): deletes the collision, returns the animated model to its manager and
 * frees the other. FUN_00467548 (0x467548): destroys the collider and frees the three models and the two at +0x2E4.
 * FUN_004ab0ac (0x4AB0AC): deletes the collision and frees the seven models. Written from the game's code. */
#include "global.h"

typedef struct Unk362780 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ char unk_254[0x8];
    /* 0x25C */ void* model1;
    /* 0x260 */ void* model2;
} Unk362780;

typedef struct Unk39DC80 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x44];
    /* 0x294 */ void* model;
    /* 0x298 */ void* models[10];
} Unk39DC80;

typedef struct Unk3B0E60 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider1;
    /* 0x250 */ char unk_250[0x28];
    /* 0x278 */ ColliderCylinder collider2;
    /* 0x2D0 */ char unk_2D0[0x28];
    /* 0x2F8 */ ColliderCylinder collider3;
    /* 0x350 */ char unk_350[0x54];
    /* 0x3A4 */ void* model;
} Unk3B0E60;

typedef struct Unk3B1EA0 {
    /* 0x0 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ ColliderCylinder collider;
    /* 0x268 */ char unk_268[0x5C];
    /* 0x2C4 */ void* model1;
    /* 0x2C8 */ void* model2;
    /* 0x2CC */ void* model3;
} Unk3B1EA0;

typedef struct Unk3B1FE8 {
    /* 0x0 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider1;
    /* 0x264 */ char unk_264[0x10];
    /* 0x274 */ ColliderCylinder collider2;
    /* 0x2CC */ char unk_2CC[0x2C];
    /* 0x2F8 */ void* models[4];
} Unk3B1FE8;

typedef struct Unk3C3D48 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x74];
    /* 0x2C4 */ Actor* other;
    /* 0x2C8 */ char unk_2C8[0x14];
    /* 0x2DC */ void* models[2];
} Unk3C3D48;

typedef struct Unk4094B4 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* model1;
    /* 0x200 */ void* model2;
} Unk4094B4;

typedef struct Unk44D874 {
    /* 0x0 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x24];
    /* 0x230 */ void* model;
    /* 0x234 */ void* animModel;
} Unk44D874;

typedef struct Unk467548 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ char unk_218[0xC0];
    /* 0x2D8 */ void* models1[3];
    /* 0x2E4 */ void* models2[2];
} Unk467548;

typedef struct Unk4AB0AC {
    /* 0x0 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x90];
    /* 0x29C */ void* models[7];
} Unk4AB0AC;

extern "C" {

void FUN_00362780(Actor* thisx, PlayState* play) {
    Unk362780* self = (Unk362780*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    if (self->actor.draw == FUN_004cb21c) {
        FUN_004d196c(thisx, &self->model1, NULL);
    } else {
        FUN_004d196c(thisx, &self->model1, &self->model2, NULL);
    }
}

void FUN_0039dc80(Unk39DC80* self, PlayState* play) {
    if (self->actor.params & 1) {
        Collider_DestroyCylinder(play, &self->collider);
    }
    FUN_004d196c(self, &self->model, NULL);
    FUN_004ff040(self, 10, self->models);
}

void FUN_003b0e60(Actor* thisx, PlayState* play) {
    Unk3B0E60* self = (Unk3B0E60*)thisx;

    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    Collider_DestroyCylinder(play, &self->collider3);
    FUN_004d196c(self, &self->model, NULL);
}

void FUN_003b1ea0(Actor* thisx, PlayState* play) {
    Unk3B1EA0* self = (Unk3B1EA0*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    if (((self->dyna.actor.params >> 14) & 3) != 2) {
        FUN_004d196c(thisx, &self->model1, NULL);
        FUN_004d196c(thisx, &self->model2, NULL);
        FUN_004d196c(thisx, &self->model3, NULL);
    }
}

void FUN_003b1fe8(Actor* thisx, PlayState* play) {
    Unk3B1FE8* self = (Unk3B1FE8*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    FUN_004d196c(self, &self->models[0], &self->models[1], &self->models[2], &self->models[3], NULL);
}

void FUN_003c3d48(Actor* thisx, PlayState* play) {
    Unk3C3D48* self = (Unk3C3D48*)thisx;

    if (self->other != NULL) {
        self->other->flags &= ~0x2000;
    }
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004ff040(thisx, 2, self->models);
}

void FUN_004094b4(Actor* thisx, PlayState* play) {
    Unk4094B4* self = (Unk4094B4*)thisx;

    if (self->model1 != NULL) {
        FUN_004d196c(thisx, &self->model1, NULL);
    }
    if (self->model2 != NULL) {
        FUN_004d196c(thisx, &self->model2, NULL);
    }
}

void FUN_0044d874(Actor* thisx, PlayState* play) {
    Unk44D874* self = (Unk44D874*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_001ee4b4(FUN_001f19e8(), self->animModel);
    self->animModel = NULL;
    FUN_004d196c(self, &self->model, NULL);
}

void FUN_00467548(Actor* thisx, PlayState* play) {
    Unk467548* self = (Unk467548*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    func_0048E654(&self->models1[0]);
    func_0048E654(&self->models1[1]);
    func_0048E654(&self->models1[2]);
    FUN_00208e4c(&self->models2[0]);
    FUN_00208e4c(&self->models2[1]);
}

void FUN_004ab0ac(Actor* thisx, PlayState* play) {
    Unk4AB0AC* self = (Unk4AB0AC*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->models[0], &self->models[1], &self->models[2], &self->models[3], &self->models[4],
                 &self->models[5], &self->models[6], NULL);
}
}
