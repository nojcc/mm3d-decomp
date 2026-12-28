/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ginko_Man/z_en_ginko_man.c. EnGinkoMan_SetupIdle, in its own file so it stays
 * out of line in EnGinkoMan_BankAward2. `this` is `self`. The animation call is Actor_ChangeAnimationByInfo2,
 * and the action it stores is FUN_0049d314 (mm's EnGinkoMan_Idle).
 * EnGinkoMan_SetupDialogue, out of line in EnGinkoMan_Stamp, stores FUN_004263a8 (mm's EnGinkoMan_Dialogue). */
#include "game/actors/En_Ginko_Man/z_en_ginko_man.h"

extern "C" {

void EnGinkoMan_SetupDialogue(EnGinkoMan* self) {
    self->actionFunc = FUN_004263a8;
}

void EnGinkoMan_SetupIdle(EnGinkoMan* self) {
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGinkoManAnimationInfo, GINKO_ANIM_SITTING);
    self->actionFunc = FUN_0049d314;
}

// 0x458F9C, mm's EnGinkoMan_Destroy by the destroy slot of the actor's profile (0x676E3C); mm's is empty, MM3D's frees
// the skeleton.
void FUN_00458f9c(Actor* thisx, PlayState* play) {
    EnGinkoMan* self = (EnGinkoMan*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
