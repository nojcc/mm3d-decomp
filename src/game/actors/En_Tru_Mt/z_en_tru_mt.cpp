/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tru_Mt/z_en_tru_mt.c.
 * MM3D's: Animation_GetLastFrame is FUN_00240c08, which also takes the skeleton, and Animation_Change is
 * FUN_0046bf8c. The last-frame locals are s32 so the return is used whole. The animation table has 17
 * entries (mm's 16): index 0x10 is accepted. */
#include "game/actors/En_Tru_Mt/z_en_tru_mt.h"

extern "C" {

s32 EnTruMt_ChangeAnim(SkelAnime* skelAnime, s16 animIndex) {
    s32 endFrame;
    s32 startFrame;
    s32 didChange = false;

    if ((animIndex >= KOUME_MT_ANIM_INJURED_LYING_DOWN) && (animIndex < KOUME_MT_ANIM_MAX)) {
        endFrame = sEnTruMtAnimationInfo[animIndex].endFrame;
        if (endFrame < 0) {
            endFrame = FUN_00240c08(skelAnime, sEnTruMtAnimationInfo[animIndex].animation);
        }

        startFrame = sEnTruMtAnimationInfo[animIndex].startFrame;
        if (startFrame < 0) {
            startFrame = FUN_00240c08(skelAnime, sEnTruMtAnimationInfo[animIndex].animation);
        }

        FUN_0046bf8c(skelAnime, sEnTruMtAnimationInfo[animIndex].animation, sEnTruMtAnimationInfo[animIndex].playSpeed,
                     startFrame, endFrame, sEnTruMtAnimationInfo[animIndex].mode,
                     sEnTruMtAnimationInfo[animIndex].morphFrames);
        didChange = true;
    }
    return didChange;
}
}
