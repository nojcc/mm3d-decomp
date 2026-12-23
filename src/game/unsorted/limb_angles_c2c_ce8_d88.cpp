/* armcc 5.04 b82 matched TU. */
/* FUN_002bf0f4 (0x2BF0F4): turns the jaw, head and arm limbs by the actor's angles. Written from the game's code. */
#include "global.h"

typedef struct Unk2BF0F4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA34];
    /* 0xC2C */ s16 unk_C2C;
    /* 0xC2E */ char unk_C2E[0xBA];
    /* 0xCE8 */ s16 unk_CE8;
    /* 0xCEA */ char unk_CEA[0x9E];
    /* 0xD88 */ s16 unk_D88;
    /* 0xD8A */ s16 unk_D8A;
} Unk2BF0F4;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}

extern "C" {

s32 FUN_002bf0f4(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk2BF0F4* self = (Unk2BF0F4*)thisx;

    if (limbIndex == 2) {
        FUN_0022ae28(mtx, 1, BINANG_TO_RAD(self->unk_C2C));
    } else if (limbIndex == 6) {
        FUN_0022ae28(mtx, 1, BINANG_TO_RAD(self->unk_CE8));
    } else if (limbIndex == 7) {
        FUN_0022ae28(mtx, 1, BINANG_TO_RAD(-self->unk_CE8));
    } else if (limbIndex == 4) {
        Matrix_RotateYS(mtx, self->unk_D8A, 1);
        FUN_0022ae28(mtx, 1, BINANG_TO_RAD(self->unk_D88));
    }
    return false;
}
}
