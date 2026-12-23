/* armcc 5.04 b82 matched TU. */
/* FUN_004abf80 (0x4ABF80): turns its limb by its frame count. Written from the game's code. */
#include "global.h"

typedef struct Unk4ABF80 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ u8 unk_20C;
    /* 0x20D */ char unk_20D[0x3];
    /* 0x210 */ s16 timer;
} Unk4ABF80;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}
static inline void Matrix_RotateZS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_0022ae28(mtx, mode, angle * (3.14159265f / 32768.0f));
}

extern "C" {

s32 FUN_004abf80(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk4ABF80* self = (Unk4ABF80*)thisx;

    if (self->unk_20C >= 2) {
        FUN_0021e974(mtx, 1, (s16)(self->timer * 0x3000) * (3.14159265f / 32768.0f));
        Matrix_RotateYS(mtx, (s16)(self->timer * 0x1A00), 1);
        Matrix_RotateZS(mtx, (s16)(self->timer * 0x2000), 1);
    }
    return 0;
}
}
