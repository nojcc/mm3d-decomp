/* armcc 5.04 b82 matched TU. */
/* FUN_002499d8 (0x2499D8): draws the model with its animation's frame while the Lens of Truth's mask is drawn.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk2499D8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ s16 unk_1FC;
    /* 0x1FE */ char unk_1FE[0xE];
    /* 0x20C */ Model* model;
} Unk2499D8;

extern "C" {

void FUN_002499d8(Unk2499D8* self, PlayState* play) {
    if (play->actorCtx.lensMaskSize == 100) {
        FUN_0012a3b4(self->model, self->unk_1FC);
        FUN_001fe898(self->model, &self->actor.modelMtx);
        FUN_0020a898(self->model, 0);
    }
}
}
