/* armcc 5.04 b82 matched TU. */
/* FUN_00535f94 (0x535F94): an OverrideLimbDraw: turns limbs 10 and 9 by the head's and the torso's rotation. Written
 * from the game's code. */
#include "global.h"

struct Unk535F94 {
    /* 0x000 */ char unk_000[0xCB8];
    /* 0xCB8 */ s16 unk_CB8;
    /* 0xCBA */ s16 unk_CBA;
    /* 0xCBC */ char unk_CBC[2];
    /* 0xCBE */ s16 unk_CBE;
    /* 0xCC0 */ s16 unk_CC0;
}; // size = 0xCC2

extern "C" {

s32 FUN_00535f94(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk535F94* self = (Unk535F94*)thisx;
    switch (limbIndex) {
        case 10:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_CBA));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_CB8));
            break;
        case 9:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_CC0));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_CBE));
            break;
    }
    return false;
}
}
