/* armcc 5.04 b82 matched TU. */
/* FUN_004c28a0 (0x4C28A0): swings its limbs 6 and 7 by its animation frame. Written from the game's code. */
#include "global.h"

typedef struct Unk4C28A0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x30];
    /* 0x228 */ SkelAnime skelAnime;
} Unk4C28A0;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}
extern "C" {

s32 FUN_004c28a0(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk4C28A0* self = (Unk4C28A0*)thisx;

    if (limbIndex == 6) {
        Matrix_RotateYS(mtx, Math_SinF(FUN_004ab850(&self->skelAnime) * (3.14159265f / 4.0f)) * 3072.0f, 1);
    } else if (limbIndex == 7) {
        Matrix_RotateYS(mtx, Math_SinF((FUN_004ab850(&self->skelAnime) + 2.5f) * (3.14159265f / 4.0f)) * 5120.0f, 1);
    }
    return 0;
}
}
