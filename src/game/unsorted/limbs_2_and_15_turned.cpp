/* armcc 5.04 b82 matched TU. */
/* FUN_00411a48 (0x411A48): turns the limb 2 by one angle and the limb 15 by two. Written from the game's code. */
#include "global.h"

typedef struct Unk411A48 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA1A];
    /* 0xC12 */ s16 unk_C12;
    /* 0xC14 */ char unk_C14[0x34];
    /* 0xC48 */ s16 unk_C48;
    /* 0xC4A */ s16 unk_C4A;
} Unk411A48;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, BINANG_TO_RAD(angle));
}

extern "C" {

s32 FUN_00411a48(PlayState* play, s32 limbIndex, MtxF* mtx, Unk411A48* self) {
    switch (limbIndex) {
        case 2:
            Matrix_RotateYS(mtx, -self->unk_C12, 1);
            break;
        case 15:
            FUN_0021e974(mtx, 1, BINANG_TO_RAD(self->unk_C48));
            Matrix_RotateYS(mtx, -self->unk_C4A, 1);
            break;
    }
    return false;
}
}
