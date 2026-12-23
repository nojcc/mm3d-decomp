/* armcc 5.04 b82 matched TU. */
/* FUN_004d1784 (0x4D1784): turns its limbs 7, 8 and 9 with its head. Written from the game's code. */
#include "global.h"

typedef struct Unk4D1784Head {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ Vec3s rot;
    /* 0x26 */ char unk_26[0xE];
    /* 0x34 */ f32 scale;
    /* 0x38 */ char unk_38[0x8];
    /* 0x40 */ s16 unk_40;
} Unk4D1784Head;
typedef struct Unk4D1784 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xD3C];
    /* 0xF34 */ Unk4D1784Head head;
} Unk4D1784;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}
extern "C" {

s32 FUN_004d1784(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk4D1784* self = (Unk4D1784*)thisx;

    if ((limbIndex == 7) || (limbIndex == 9) || (limbIndex == 8)) {
        Unk4D1784Head* head = &self->head;

        FUN_0021e974(mtx, 1, head->rot.x * (3.14159265f / 32768.0f));
        Matrix_RotateYS(mtx, head->rot.y, 1);
        FUN_0022ae28(mtx, 1, head->rot.z * (3.14159265f / 32768.0f));
    }
    return 0;
}
}
