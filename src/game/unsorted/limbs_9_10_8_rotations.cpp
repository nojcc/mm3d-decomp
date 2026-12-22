/* armcc 5.04 b82 matched TU. */
/* FUN_00411ae4 (0x411AE4): an OverrideLimbDraw: turns limbs 9 and 10 about z. FUN_00458fa4 (0x458FA4): an
 * OverrideLimbDraw: turns limbs 9 and 8 by the head's and the torso's rotation. Written from the game's code. */
#include "global.h"

struct Unk411AE4 {
    /* 0x000 */ char unk_000[0xBC2];
    /* 0xBC2 */ s16 unk_BC2;
    /* 0xBC4 */ char unk_BC4[2];
    /* 0xBC6 */ s16 unk_BC6;
}; // size = 0xBC8

struct Unk458FA4 {
    /* 0x000 */ char unk_000[0x908];
    /* 0x908 */ s16 unk_908;
    /* 0x90A */ s16 unk_90A;
    /* 0x90C */ char unk_90C[2];
    /* 0x90E */ s16 unk_90E;
    /* 0x910 */ s16 unk_910;
}; // size = 0x912

extern "C" {

s32 FUN_00411ae4(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk411AE4* self = (Unk411AE4*)thisx;
    if (limbIndex == 9) {
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_BC2));
    } else if (limbIndex == 10) {
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_BC6));
    }
    return false;
}

s32 FUN_00458fa4(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk458FA4* self = (Unk458FA4*)thisx;
    if (limbIndex == 9) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_90A));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_908));
    } else if (limbIndex == 8) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_910));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_90E));
    }
    return false;
}
}
