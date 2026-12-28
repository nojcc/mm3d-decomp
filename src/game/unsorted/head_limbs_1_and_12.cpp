/* armcc 5.04 b82 matched TU. */
/* FUN_004c31c4 (0x4C31C4): turns its limbs 1 and 12 with its head. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

s32 FUN_004c31c4(PlayState* play, s32 limbIndex, MtxF* mtx, EnInvadepoh* self) {
    EnInvadepohModelInfo* modelInfo = &self->modelInfo;

    switch (limbIndex) {
        case 12:
            FUN_0021e974(mtx, 1, modelInfo->headRot.y * (3.14159265f / 32768.0f));
            Mtx_RotateYS(mtx, modelInfo->headRot.z, 1);
            FUN_0022ae28(mtx, 1, modelInfo->headRot.x * (3.14159265f / 32768.0f));
            break;
        case 1:
            FUN_0021e974(mtx, 1, (s16)(modelInfo->torsoRotScaleY * modelInfo->headRot.y) * (3.14159265f / 32768.0f));
            break;
    }
    return 0;
}
}
