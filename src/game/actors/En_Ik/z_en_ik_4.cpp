/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ik/z_en_ik.c: EnIk_CheckActions, with EnIk_SetupRun inlined, apart from the functions it
 * calls, which armcc would inline too. MM3D's differences: the animation is an index, and EnIk_SetupRun clears
 * unk_E84. FUN_00333f3c is mm's EnIk_ChooseAttack, and FUN_0053fdac its EnIk_RunTowardsPlayer. */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

static void EnIk_SetupRun(EnIk* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)9, -4.0f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_TWINROBA_SHOOT_VOICE);
    self->actor.speed = 2.5f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = FUN_0053fdac;
    self->unk_E84 = 0;
}

void EnIk_CheckActions(EnIk* self, PlayState* play) {
    if (!EnIk_IsChangingAction(self, play) && !FUN_00333f3c(self)) {
        if (self->drawArmorFlags != 0) {
            EnIk_SetupRun(self);
        } else {
            EnIk_SetupWalk(self);
        }
    }
}
}
