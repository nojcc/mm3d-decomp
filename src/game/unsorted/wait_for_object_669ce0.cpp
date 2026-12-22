/* armcc 5.04 b82 matched TU. */
/* FUN_003eaaec (0x3EAAEC): waits for its object, then goes to FUN_00311bc8. Written from the game's code. */
#include "global.h"

typedef struct Unk3EAAEC {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x90];
    /* 0x288 */ void* actionFunc;
    /* 0x28C */ char unk_28C[0x3];
    /* 0x28F */ s8 objectSlot;
} Unk3EAAEC;

static inline s16 GetObjectId(s32 type) {
    return D_00669CE0[type];
}

extern "C" {

void FUN_003eaaec(Actor* thisx, PlayState* play) {
    Unk3EAAEC* self = (Unk3EAAEC*)thisx;

    s32 slot = Object_GetSlot(&play->objectCtx, GetObjectId(thisx->params - 5));

    if (slot >= 0) {
        self->actionFunc = (void*)FUN_00311bc8;
        self->objectSlot = slot;
    }
}
}
