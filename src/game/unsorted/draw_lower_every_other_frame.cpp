/* armcc 5.04 b82 matched TU. */
/* FUN_00495e30 (0x495E30): as mm's EnStream_Draw: draws the model one unit lower on every other frame. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk495E30 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC6];
    /* 0x2BE */ u8 unk_2BE;
    /* 0x2BF */ char unk_2BF[0x5];
    /* 0x2C4 */ void* model;
} Unk495E30;

extern "C" {

void FUN_00495e30(Unk495E30* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);

    mtx.mf[1][3] += (self->unk_2BE & 1) ? -1.0f : 0.0f;
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
