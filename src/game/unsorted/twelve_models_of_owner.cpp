/* armcc 5.04 b82 matched TU. */
/* FUN_002c2270 (0x2C2270): finds its owner, and makes its twelve models once the owner's object is loaded. Written from
 * the game's code. */
#include "global.h"

struct Unk2C2270Model {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s32 unk_4;
};

struct Unk2C2270Owner {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ s32 slot;
};

struct Unk2C2270 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* actionFunc;
    /* 0x1FC */ Unk2C2270Owner* owner;
    /* 0x200 */ Unk2C2270Model* models[12];
    /* 0x230 */ s16 unk_230;
    /* 0x232 */ s16 firstModel;
};

extern "C" {

void FUN_002c2270(Unk2C2270* self, PlayState* play) {
    s32 i;

    if (self->owner == NULL) {
        self->owner = (Unk2C2270Owner*)Actor_Find(&play->actorCtx, 83, 4);
        if (self->owner == NULL) {
            return;
        }
    }
    if (Object_IsLoaded(&play->objectCtx, self->owner->slot)) {
        self->actor.objectSlot = self->owner->slot;
        if (play->sceneNum == 114) {
            self->firstModel = 12;
        } else {
            self->firstModel = 0;
        }
        for (i = 0; i < 12; i++) {
            s32 model = D_0062549C[self->firstModel + i];

            if (model != -1) {
                self->models[i] = (Unk2C2270Model*)func_003B9C2C(&self->actor, play, model, 1);
                self->models[i]->unk_4 = 0xFF;
            }
        }
        self->unk_230 = 0;
        self->actor.textId = 0x5A54;
        self->actionFunc = (void*)FUN_005726d8;
    }
}
}
