/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.c.
 * FUN_003898b0 is mm's EnWallmas_OverrideLimbDraw: EnWallmas_Draw passes it to SkelAnime_DrawOpa (0x4637F4). MM3D's:
 * - the limb's matrix is moved with Mtx_Translate (0x389934) where mm changes the limb's position; the root is limb 0
 *   (0x3898B4)
 * - the hand stays up once unk_28D is set (0x3898F0)
 * - the part of the animation that is left is divided out first and then multiplied by 1600 (0x389910, 0x389918)
 * - the frames are read by SkelAnime_GetEndFrame, whose load armlink puts in place of the call (0x3898FC), and
 *   FUN_004ab850 (0x389908). */
#include "game/actors/En_Wallmas/z_en_wallmas.h"

extern "C" {

s32 FUN_003898b0(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnWallmas* self = (EnWallmas*)thisx;

    if (limbIndex == 0) {
        f32 z = 0.0f;

        if (self->actionFunc != EnWallmas_TakePlayer) {
            z -= 1600.0f;
        } else {
            f32 rest = 0.0f;

            if (!self->unk_28D) {
                f32 endFrame = SkelAnime_GetEndFrame(&self->skelAnime);

                rest = (endFrame - FUN_004ab850(&self->skelAnime)) / endFrame;
            }
            z -= rest * 1600.0f;
        }
        Mtx_Translate(mtx, 0.0f, 0.0f, z);
    }

    return false;
}
}
