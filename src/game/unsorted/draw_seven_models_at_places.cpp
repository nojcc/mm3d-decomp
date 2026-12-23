/* armcc 5.04 b82 matched TU. */
/* FUN_00503094 (0x503094): draws its seven models at their places. Written from the game's code. */
#include "global.h"

struct Unk503094Part {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ char unk_0C[0x8];
};

struct Unk503094 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x18];
    /* 0x210 */ Unk503094Part parts[7];
    /* 0x29C */ void* models[7];
};

extern "C" {

void FUN_00503094(Unk503094* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);
    s32 i;

    for (i = 0; i < 7; i++) {
        CopyF32(&mtx.mf[0][3], &self->parts[i].pos.x);
        CopyF32(&mtx.mf[1][3], &self->parts[i].pos.y);
        CopyF32(&mtx.mf[2][3], &self->parts[i].pos.z);
        if (self->models[i] != NULL) {
            FUN_001fe898(self->models[i], &mtx);
            FUN_0020a898(self->models[i], 0);
        }
    }
}
}
