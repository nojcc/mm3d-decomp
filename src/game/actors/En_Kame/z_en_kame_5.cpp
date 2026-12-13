/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kame/z_en_kame.c: EnKame_FlipUpright. Its own file so the walk setup inlines
 * here and the out-of-line copy stays out of line. `this` is `self`. The frame test reads through
 * FUN_004d19ec, as the other Snapper functions do.
 * EnKame_FlipUpright does not match yet (NON_MATCHING). */
// The header declares the out-of-line EnKame_SetupWalk. This file's copy is static so it inlines.
#define EnKame_SetupWalk EnKame_SetupWalk_OutOfLine
#include "game/actors/En_Kame/z_en_kame.h"
#undef EnKame_SetupWalk

extern "C" {

#ifdef NON_MATCHING
// 6 off, the same length. The timer and targetRotY share a base at this+0xC00; armcc computes that base in r0
// after the frame product, and the product is in r1. The game computes the base in r1 first and the product in r0.
static void EnKame_SetupWalk(EnKame* self) {
    Animation_MorphToLoop(&self->snapperSkelAnime, ENKAME_ANIM_WALK, -5.0f);
    self->actor.speed = 0.5f;
    self->timer =
        FUN_00240c08(&self->snapperSkelAnime, ENKAME_ANIM_WALK) * ((s32)Rand_ZeroFloat(5.0f) + 3) * 3.0f / 2.0f + 0.5f;
    self->targetRotY = self->actor.shape.rot.y;
    self->collider.base.acFlags |= (AC_HARD | AC_ON);
    self->collider.base.colMaterial = COL_MATERIAL_HARD;
    self->actionFunc = EnKame_Walk;
}

void EnKame_FlipUpright(EnKame* self, PlayState* play) {
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        EnKame_SetupWalk(self);
    } else if (FUN_004d19ec(&self->snapperSkelAnime) >= 10.0f) {
        self->actor.shape.shadowDraw = NULL;
        self->collider.base.acFlags &= ~AC_ON;
        self->collider.elem.acDmgInfo.dmgFlags &= ~0x8000;
    }
}
#endif
}
