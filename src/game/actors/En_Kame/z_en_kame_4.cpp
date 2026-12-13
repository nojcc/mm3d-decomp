/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kame/z_en_kame.c: EnKame_Flip. Its own file so the walk and struggle setups inline
 * here and the out-of-line copies in the other files stay out of line. `this` is `self`. The upside-down timer
 * is 300 (mm's 200). The struggle setup stores the speed before the collider flags. */
// The header declares the out-of-line EnKame_SetupWalk. This file's copy is static so it inlines.
#define EnKame_SetupWalk EnKame_SetupWalk_OutOfLine
#include "game/actors/En_Kame/z_en_kame.h"
#undef EnKame_SetupWalk

extern "C" {

#define EN_KAME_FLIP_TYPE_UPSIDE_DOWN 0
#define EN_KAME_FLIP_TYPE_RIGHTSIDE_UP 1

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

static void EnKame_SetupStruggle(EnKame* self) {
    FUN_00515538(&self->snapperSkelAnime, ENKAME_ANIM_WIGGLE_LEGS, -3.0f);
    self->actor.speed = 0.0f;
    self->collider.base.acFlags |= AC_ON;
    self->collider.base.acFlags &= ~AC_HARD;
    self->collider.base.colMaterial = COL_MATERIAL_HIT6;
    self->actionFunc = EnKame_Struggle;
}

void EnKame_Flip(EnKame* self, PlayState* play) {
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        if (self->flipType == EN_KAME_FLIP_TYPE_RIGHTSIDE_UP) {
            EnKame_SetupWalk(self);
        } else {
            self->timer = 300;
            EnKame_SetupStruggle(self);
        }
    }
}
}
