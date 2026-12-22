/* armcc 5.04 b82 matched TU. */
/* FUN_0026b51c (0x26B51C): an actor's OverrideLimbDraw: turns the head and the torso by what the actor looks at.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk26B51C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB60];
    /* 0xD58 */ s16 unk_D58;
    /* 0xD5A */ s16 unk_D5A;
    /* 0xD5C */ char unk_D5C[0x2];
    /* 0xD5E */ s16 unk_D5E;
    /* 0xD60 */ s16 unk_D60;
} Unk26B51C;

extern "C" {

s32 FUN_0026b51c(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk26B51C* self = (Unk26B51C*)thisx;

    switch (limbIndex) {
        case 9:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_D5A));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_D58));
            break;
        case 8:
            if ((self->actor.params & 0x1F) != 8) {
                FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->unk_D60));
                FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->unk_D5E));
            }
            break;
    }
    return false;
}
}
