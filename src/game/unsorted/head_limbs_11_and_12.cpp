/* armcc 5.04 b82 matched TU. */
/* FUN_004c328c (0x4C328C): turns its limbs 11 and 12 with its head. Written from the game's code. */
#include "global.h"

typedef struct Unk4D9E1CHead {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ Vec3s rot;
    /* 0x26 */ char unk_26[0xE];
    /* 0x34 */ f32 scale;
    /* 0x38 */ char unk_38[0x8];
    /* 0x40 */ s16 unk_40;
} Unk4D9E1CHead;
typedef struct Unk4D9E1C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xD3C];
    /* 0xF34 */ Unk4D9E1CHead head;
} Unk4D9E1C;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}
extern "C" {

s32 FUN_004c328c(PlayState* play, s32 limbIndex, MtxF* mtx, Unk4D9E1C* self) {
    Unk4D9E1CHead* head = &self->head;

    switch (limbIndex) {
        case 12:
            FUN_0021e974(mtx, 1, head->rot.y * (3.14159265f / 32768.0f));
            Matrix_RotateYS(mtx, head->rot.z, 1);
            FUN_0022ae28(mtx, 1, head->rot.x * (3.14159265f / 32768.0f));
            break;
        case 11:
            FUN_0021e974(mtx, 1, (s16)(head->scale * head->rot.y) * (3.14159265f / 32768.0f));
            FUN_0022ae28(mtx, 1, head->unk_40 * (3.14159265f / 32768.0f));
            break;
    }
    return 0;
}
}
