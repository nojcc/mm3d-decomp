/* armcc 5.04 b82 matched TU. */
/* FUN_0059debc (0x59DEBC): makes the models of its kind. Written from the game's code. */
#include "global.h"

struct Unk59DEBC {
    /* 0x00 */ s32 kind;
    /* 0x04 */ void* lastModel;
    /* 0x08 */ void* models[4];
};

extern "C" {

void FUN_0059debc(Unk59DEBC* self, Actor* actor, PlayState* play, s32 kind) {
    s32 objectIds[3] = { 3, 138, 3 };
    s32 cmbs[3] = { 1, 2, 1 };
    s32 lastCmbs[3] = { 0, 1, 0 };
    s32 i;

    self->kind = kind;
    for (i = 0; i < 4; i++) {
        self->models[i] = FUN_00203a30(actor, play, objectIds[self->kind], cmbs[self->kind], 1);
    }
    self->lastModel = FUN_00203a30(actor, play, objectIds[self->kind], lastCmbs[self->kind], 1);
}
}
