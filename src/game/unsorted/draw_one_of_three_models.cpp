/* armcc 5.04 b82 matched TU. */
/* FUN_00487764 (0x487764): draws one of its three models. Written from the game's code. */
#include "global.h"

struct Unk487764 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4C];
    /* 0x244 */ s16 kind;
    /* 0x246 */ char unk_246[0xA];
    /* 0x250 */ void* models[3];
};

extern "C" {

void FUN_00487764(Unk487764* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);

    switch (self->kind) {
        case 0:
            if (self->models[0] != NULL) {
                FUN_001fe898(self->models[0], &mtx);
                FUN_0020a898(self->models[0], 0);
            }
            break;
        case 1:
            FUN_0021d250(&mtx, 1, 0.1f, 0.1f, 0.1f);
            if (self->models[1] != NULL) {
                FUN_001fe898(self->models[1], &mtx);
                FUN_0020a898(self->models[1], 0);
            }
            break;
        default:
            FUN_0021d250(&mtx, 1, 0.1f, 0.1f, 0.1f);
            if (self->models[2] != NULL) {
                FUN_001fe898(self->models[2], &mtx);
                FUN_0020a898(self->models[2], 0);
            }
            break;
    }
}
}
