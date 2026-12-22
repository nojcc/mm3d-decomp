/* armcc 5.04 b82 matched TU. */
/* FUN_00367bdc (0x367BDC): draws its two models with its matrix, the second when there is one. FUN_00464e70
 * (0x464E70): draws each of its two models with its matrix when there is one. FUN_00474ee8 (0x474EE8): draws the
 * model of its kind while its object is the one drawn with. FUN_004951a0 (0x4951A0): runs its kind's function and
 * draws its two models with its matrix. Written from the game's code. */
#include "global.h"
#include "unk_65c534.h"

typedef struct Unk367BDC {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x6C];
    /* 0x264 */ void* model1;
    /* 0x268 */ void* model2;
} Unk367BDC;

typedef struct Unk464E70 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* model1;
    /* 0x200 */ void* model2;
} Unk464E70;

typedef struct Unk474EE8 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2];
    /* 0x1FA */ u8 type;
    /* 0x1FB */ char unk_1FB[0x2];
    /* 0x1FD */ s8 objectSlot;
    /* 0x1FE */ char unk_1FE[0x6];
    /* 0x204 */ void* models[4];
} Unk474EE8;

typedef struct Unk4951A0 {
    /* 0x0 */ DynaPolyActor dyna;
    /* 0x20C */ void* model1;
    /* 0x210 */ void* model2;
} Unk4951A0;

extern "C" {

void FUN_00367bdc(Actor* thisx, PlayState* play) {
    Unk367BDC* self = (Unk367BDC*)thisx;

    FUN_001fe898(self->model1, &self->actor.modelMtx);
    FUN_0020a898(self->model1, 0);
    if (self->model2 != NULL) {
        FUN_001fe898(self->model2, &self->actor.modelMtx);
        FUN_0020a898(self->model2, 0);
    }
}

void FUN_00464e70(Actor* thisx, PlayState* play) {
    Unk464E70* self = (Unk464E70*)thisx;

    if (self->model1 != NULL) {
        FUN_001fe898(self->model1, &self->actor.modelMtx);
        FUN_0020a898(self->model1, 0);
    }
    if (self->model2 != NULL) {
        FUN_001fe898(self->model2, &self->actor.modelMtx);
        FUN_0020a898(self->model2, 0);
    }
}

void FUN_00474ee8(Actor* thisx, PlayState* play) {
    Unk474EE8* self = (Unk474EE8*)thisx;

    if (thisx->objectSlot == self->objectSlot) {
        void* model = self->models[self->type];

        if (model != NULL) {
            FUN_001fe898(model, &thisx->modelMtx);
            FUN_0020a898(model, 0);
        }
    }
}

void FUN_004951a0(Actor* thisx, PlayState* play) {
    Unk4951A0* self = (Unk4951A0*)thisx;
    Unk65C534* info = &D_0065C534[self->dyna.actor.params & 0xF];

    if (info->func != NULL) {
        info->func(&self->dyna.actor, play);
    }
    if (self->model1 != NULL) {
        FUN_001fe898(self->model1, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->model1, info->unk_18);
    }
    if (self->model2 != NULL) {
        FUN_001fe898(self->model2, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->model2, info->unk_18);
    }
}
}
