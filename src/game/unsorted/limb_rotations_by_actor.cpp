/* armcc 5.04 b82 matched TU. */
/* FUN_002effd0 (0x2EFFD0): an OverrideLimbDraw: turns limbs 14 and 7 by the head's and the torso's rotation, halved
 * about z. FUN_002f0e74 (0x2F0E74): an OverrideLimbDraw: turns limbs 14 and 7 by two rotations about y and half of
 * the head's about z. FUN_002f026c (0x2F026C): an OverrideLimbDraw: turns the head, and the torso unless one of two
 * animations plays. FUN_002f033c (0x2F033C): an OverrideLimbDraw: turns the head, about z only while one of two
 * animations plays, and the torso. FUN_002f0b70 (0x2F0B70): an OverrideLimbDraw: turns limb 14, or limb 9 of the
 * other kind, by the head's rotation. FUN_00330fb8 (0x330FB8): an OverrideLimbDraw: turns limb 14 by the head's
 * rotation. FUN_003e4a54 (0x3E4A54): an OverrideLimbDraw: turns limbs 14, 16 and 17. Written from the game's code. */
#include "global.h"

struct Unk2EFFD0 {
    /* 0x000 */ char unk_000[0xB98];
    /* 0xB98 */ Vec3s headRot;
    /* 0xB9E */ char unk_B9E[0x2];
    /* 0xBA0 */ s16 unk_BA0;
    /* 0xBA2 */ s16 unk_BA2;
}; // size = 0xBA4

struct Unk2F0E74 {
    /* 0x000 */ char unk_000[0x51A];
    /* 0x51A */ s16 unk_51A;
    /* 0x51C */ s16 unk_51C;
    /* 0x51E */ char unk_51E[4];
    /* 0x522 */ s16 unk_522;
}; // size = 0x524

struct Unk2F026C {
    /* 0x000 */ char unk_000[0x238];
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ char unk_23C[0x2A4];
    /* 0x4E0 */ s16 unk_4E0;
    /* 0x4E2 */ s16 unk_4E2;
    /* 0x4E4 */ char unk_4E4[2];
    /* 0x4E6 */ s16 unk_4E6;
    /* 0x4E8 */ s16 unk_4E8;
}; // size = 0x4EC

struct Unk2F033C {
    /* 0x000 */ char unk_000[0x238];
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ char unk_23C[0x2A4];
    /* 0x4E0 */ s16 unk_4E0;
    /* 0x4E2 */ s16 unk_4E2;
    /* 0x4E4 */ char unk_4E4[2];
    /* 0x4E6 */ s16 unk_4E6;
    /* 0x4E8 */ s16 unk_4E8;
}; // size = 0x4EC

struct Unk2F0B70 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x768];
    /* 0x960 */ s16 unk_960;
    /* 0x962 */ s16 unk_962;
}; // size = 0x964

struct Unk330FB8 {
    /* 0x000 */ char unk_000[0xCFA];
    /* 0xCFA */ s16 unk_CFA;
    /* 0xCFC */ s16 unk_CFC;
}; // size = 0xCFE

struct Unk3E4A54 {
    /* 0x0000 */ char unk_0000[0x234];
    /* 0x0234 */ s16 unk_234;
    /* 0x0236 */ char unk_0236[0xE90];
    /* 0x10C6 */ s16 unk_10C6;
}; // size = 0x10C8

extern "C" {

s32 FUN_002effd0(PlayState* play, s32 limbIndex, MtxF* mtx, Unk2EFFD0* self) {
    s16 half = self->headRot.x >> 1;
    if (limbIndex == 14) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->headRot.y));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(half));
    } else if (limbIndex == 7) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_BA0));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(half));
    }
    return false;
}

s32 FUN_002f0e74(PlayState* play, s32 limbIndex, MtxF* mtx, Unk2F0E74* self) {
    s16 half = self->unk_51A >> 1;
    if (limbIndex == 14) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_51C));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(half));
    } else if (limbIndex == 7) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_522));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(half));
    }
    return false;
}

s32 FUN_002f026c(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk2F026C* self = (Unk2F026C*)thisx;
    if (limbIndex == 12) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E2));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E0));
    } else if (limbIndex == 1) {
        s32 animation = self->unk_238;
        if (animation != 7 && animation != 3) {
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E8));
            if (animation == 9 || animation == 6) {
                FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E6));
            }
        }
    }
    return false;
}

s32 FUN_002f033c(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk2F033C* self = (Unk2F033C*)thisx;
    if (limbIndex == 12) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E2));
        s32 animation = self->unk_238;
        if (animation == 5 || animation == 2) {
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E0));
        }
    } else if (limbIndex == 11) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E8));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4E6));
    }
    return false;
}

s32 FUN_002f0b70(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk2F0B70* self = (Unk2F0B70*)thisx;
    if (self->actor.params & 0x100) {
        if (limbIndex == 14) {
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_962));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_960));
        }
    } else if (limbIndex == 9) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_962));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_960));
    }
    return false;
}

s32 FUN_00330fb8(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk330FB8* self = (Unk330FB8*)thisx;
    if (limbIndex == 14) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_CFC));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_CFA));
    }
    return false;
}

s32 FUN_003e4a54(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk3E4A54* self = (Unk3E4A54*)thisx;
    if (limbIndex == 14) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_234));
    } else if (limbIndex == 16) {
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_10C6));
    } else if (limbIndex == 17) {
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(-self->unk_10C6));
    }
    return false;
}
}
