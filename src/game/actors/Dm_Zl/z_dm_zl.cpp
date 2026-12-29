/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Zl/z_dm_zl.c.
 * DmZl_Init. `this` is `self`. The skeleton is FUN_00222064 with zeros where mm passes the flex skeleton,
 * and the face block is set up with SkelAnime_SetFaceAnimations. DmZl_ChangeAnim is inlined: the last frame
 * is FUN_00240c0c and the change is FUN_0046bf8c. Bit 3 of unk_020[0] is set. */
#include "game/actors/Dm_Zl/z_dm_zl.h"

extern "C" {

extern AnimationInfo sAnimationInfo[];

#ifdef NON_MATCHING
// 10 off, the same length. The arguments of FUN_00222064 are set up in another order (0x2D9508 to 0x2D9510), and the
// game loads the table's address before it forms &skelAnime (0x2D954C). unk_2BA is stored before ActorShape_Init, as in
// mm; lockOnArrowOffset is stored first (0x2D94E0).

static void DmZl_ChangeAnim(SkelAnime* skelAnime, AnimationInfo* animInfo, u16 animIndex) {
    f32 endFrame;

    animInfo += animIndex;
    if (animInfo->frameCount < 0.0f) {
        endFrame = FUN_00240c0c(skelAnime, animInfo->animation);
    } else {
        endFrame = animInfo->frameCount;
    }

    FUN_0046bf8c(skelAnime, animInfo->animation, animInfo->playSpeed, animInfo->startFrame, endFrame, animInfo->mode,
                 animInfo->morphFrames);
}

void DmZl_Init(Actor* thisx, PlayState* play) {
    DmZl* self = (DmZl*)thisx;

    self->actor.lockOnArrowOffset = 1000.0f;
    self->animIndex = ZELDA_ANIM_FACING_AWAY;
    self->unk_2BA = 0;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 24.0f);
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 0, 0, 0, 0);
    SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, 2, 1);
    DmZl_ChangeAnim(&self->skelAnime, &sAnimationInfo[self->animIndex], 0);
    Actor_SetScale(&self->actor, 0.01f);
    self->actionFunc = DmZl_DoNothing;
    self->actor.unk_020[0] |= 8;
}
#endif
}
