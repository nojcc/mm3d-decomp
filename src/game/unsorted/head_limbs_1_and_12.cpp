/* armcc 5.04 b82 matched TU. */
/* FUN_004c31c4 (0x4C31C4): turns its limbs 1 and 12 with its head. Written from the game's code. */
#include "global.h"
#include "unk_4d9dac.h"

static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}
extern "C" {

s32 FUN_004c31c4(PlayState* play, s32 limbIndex, MtxF* mtx, Unk4D9DAC* self) {
    Unk4D9DACHead* head = &self->head;

    switch (limbIndex) {
        case 12:
            FUN_0021e974(mtx, 1, head->rot.y * (3.14159265f / 32768.0f));
            Matrix_RotateYS(mtx, head->rot.z, 1);
            FUN_0022ae28(mtx, 1, head->rot.x * (3.14159265f / 32768.0f));
            break;
        case 1:
            FUN_0021e974(mtx, 1, (s16)(head->scale * head->rot.y) * (3.14159265f / 32768.0f));
            break;
    }
    return 0;
}
}
