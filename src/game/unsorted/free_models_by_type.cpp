/* armcc 5.04 b82 matched TU. */
/* FUN_00450820 (0x450820): frees its seven models, or the first alone when its type is 1. FUN_004b3b88 (0x4B3B88):
 * frees the models its type set up, and removes its collision for the types 1 and 2. Written from the game's code. */
#include "global.h"

typedef struct Unk450820 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ void* models[7];
} Unk450820;

typedef struct Unk4B3B88 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x1C];
    /* 0x218 */ void* models[3];
    /* 0x224 */ void* model1;
    /* 0x228 */ void* model2;
} Unk4B3B88;

static inline void FreeModel(void** model) {
    if (*model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), *model);
        *model = NULL;
    }
}

extern "C" {

void FUN_00450820(Actor* thisx, PlayState* play) {
    Unk450820* self = (Unk450820*)thisx;

    if ((thisx->params & 0xF) != 1) {
        struct Unk1097F4* mgr = FUN_001f19e8();

        if (self->models[0] != NULL) {
            FUN_001ee4b4(mgr, self->models[0]);
            self->models[0] = NULL;
        }

        if (self->models[1] != NULL) {
            FUN_001ee4b4(mgr, self->models[1]);
            self->models[1] = NULL;
        }

        if (self->models[2] != NULL) {
            FUN_001ee4b4(mgr, self->models[2]);
            self->models[2] = NULL;
        }

        if (self->models[3] != NULL) {
            FUN_001ee4b4(mgr, self->models[3]);
            self->models[3] = NULL;
        }

        if (self->models[4] != NULL) {
            FUN_001ee4b4(mgr, self->models[4]);
            self->models[4] = NULL;
        }

        if (self->models[5] != NULL) {
            FUN_001ee4b4(mgr, self->models[5]);
            self->models[5] = NULL;
        }

        if (self->models[6] != NULL) {
            FUN_001ee4b4(mgr, self->models[6]);
            self->models[6] = NULL;
        }
    } else {
        func_0048E654(&self->models[0]);
    }
}

static inline void RemoveCollision(PlayState* play, s32 bgId) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, bgId);
}

void FUN_004b3b88(Actor* thisx, PlayState* play) {
    Unk4B3B88* self = (Unk4B3B88*)thisx;

    switch (thisx->params & 0xF) {
        case 0:
            FreeModel(&self->models[0]);
            FreeModel(&self->models[1]);
            FreeModel(&self->models[2]);
            break;
        case 1:
            FUN_004d196c(self, &self->model1, NULL);
            RemoveCollision(play, self->bgId);
            break;
        case 2:
            FUN_004d196c(self, &self->model2, NULL);
            RemoveCollision(play, self->bgId);
            break;
    }
}
}
