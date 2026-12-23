/* armcc 5.04 b82 matched TU. */
/* FUN_0021eff4 (0x21EFF4): resets a triangle's hit info and its distance, and returns true. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk21EFF4 {
    /* 0x00 */ char unk_0[0x4];
    /* 0x04 */ void* unk_04;
    /* 0x08 */ char unk_8[0x8];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ char unk_11[0x1C];
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ char unk_2E[0x2];
    /* 0x30 */ void* unk_30;
    /* 0x34 */ char unk_34[0x4];
    /* 0x38 */ void* unk_38;
    /* 0x3C */ char unk_3C[0x40];
    /* 0x7C */ f32 unk_7C;
} Unk21EFF4;

extern "C" {

static inline s32 ResetAT(PlayState* play, Unk21EFF4* elem) {
    elem->unk_10 &= ~6;
    elem->unk_04 = NULL;
    return true;
}

static inline s32 ResetAC(PlayState* play, Unk21EFF4* elem) {
    elem->unk_2D &= ~0x42;
    elem->unk_30 = NULL;
    elem->unk_38 = NULL;
    elem->unk_7C = 1.0e38f;
    return true;
}

s32 FUN_0021eff4(PlayState* play, Unk21EFF4* elem) {
    ResetAT(play, elem);
    return ResetAC(play, elem);
}
}
