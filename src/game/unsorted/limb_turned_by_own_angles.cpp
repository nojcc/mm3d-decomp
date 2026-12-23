/* armcc 5.04 b82 matched TU. */
/* FUN_0029d278 (0x29D278): turns the limb by the actor's angles when it is the one the actor turns. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk29D278 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x9A4];
    /* 0xB9C */ s32 unk_B9C;
    /* 0xBA0 */ char unk_BA0[0x68];
    /* 0xC08 */ Vec3s unk_C08;
} Unk29D278;

extern "C" {

static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, BINANG_TO_RAD(angle));
}

s32 FUN_0029d278(PlayState* play, s32 limbIndex, MtxF* mtx, Unk29D278* self) {
    if (self->unk_B9C == limbIndex) {
        if (limbIndex == 0 || limbIndex == 2 || limbIndex == 3 || limbIndex == 4 || limbIndex == 5 || limbIndex == 6 ||
            limbIndex == 7 || limbIndex == 8 || limbIndex == 9 || limbIndex == 11 || limbIndex == 12 ||
            limbIndex == 14 || limbIndex == 15 || limbIndex == 16 || limbIndex == 17 || limbIndex == 18 ||
            limbIndex == 19) {
            FUN_0021e974(mtx, 1, BINANG_TO_RAD(self->unk_C08.x));
            Matrix_RotateYS(mtx, self->unk_C08.y, 1);
            FUN_0022ae28(mtx, 1, BINANG_TO_RAD(self->unk_C08.z));
        }
    }
    return false;
}
}
