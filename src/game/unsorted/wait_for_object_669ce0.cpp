/* armcc 5.04 b82. FUN_003eaaec is NON_MATCHING: see the comment on it. */
/* FUN_003eaaec (0x3EAAEC): waits for its object, then goes to FUN_00311bc8. Written from the game's code. */
#include "global.h"

typedef struct Unk3EAAEC {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x90];
    /* 0x288 */ void* actionFunc;
    /* 0x28C */ char unk_28C[0x3];
    /* 0x28F */ s8 objectSlot;
} Unk3EAAEC;

extern "C" {

#ifdef NON_MATCHING
// About 2 words off. It matches with the table read through a getter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_003eaaec(Actor* thisx, PlayState* play) {
    Unk3EAAEC* self = (Unk3EAAEC*)thisx;

    s32 slot = Object_GetSlot(&play->objectCtx, D_00669CE0[thisx->params - 5]);

    if (slot >= 0) {
        self->actionFunc = (void*)FUN_00311bc8;
        self->objectSlot = slot;
    }
}
#endif
}
