/* armcc 5.04 b82 matched TU. */
/* FUN_004ec1b0 (0x4EC1B0): turns the limbs 3, 4 and 5 by an angle each. FUN_004f69ec (0x4F69EC): turns the limbs 4,
 * 9 and 11 by an angle each. FUN_004fd134 (0x4FD134): turns the limbs 2, 7 and 11 by an angle each. FUN_0050df60
 * (0x50DF60): turns the limbs 12, 13 and 14, 15 by an angle each. Written from the game's code. */
#include "global.h"

typedef struct Unk4EC1B0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCC];
    /* 0x2C4 */ s16 unk_2C4;
    /* 0x2C6 */ char unk_2C6[0x4];
    /* 0x2CA */ s16 unk_2CA;
} Unk4EC1B0;

extern "C" {

s32 FUN_004ec1b0(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk4EC1B0* self = (Unk4EC1B0*)thisx;

    switch (limbIndex) {
        case 3:
        case 4:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2C4));
            break;
        case 5:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2CA));
            break;
    }
    return 0;
}

s32 FUN_004f69ec(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk4EC1B0* self = (Unk4EC1B0*)thisx;

    switch (limbIndex) {
        case 4:
        case 9:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2C4));
            break;
        case 11:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2CA));
            break;
    }
    return 0;
}

s32 FUN_004fd134(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk4EC1B0* self = (Unk4EC1B0*)thisx;

    switch (limbIndex) {
        case 2:
        case 7:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2C4));
            break;
        case 11:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2CA));
            break;
    }
    return 0;
}

s32 FUN_0050df60(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk4EC1B0* self = (Unk4EC1B0*)thisx;

    switch (limbIndex) {
        case 12:
        case 13:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2C4));
            break;
        case 14:
        case 15:
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2CA));
            break;
    }
    return 0;
}
}
