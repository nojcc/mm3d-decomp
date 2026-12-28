/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ds2n/z_en_ds2n.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnDs2n_Init
 * makes the skeleton with FUN_00222064 (mm's SkelAnime_InitFlex) and EnDs2n_SetupIdle changes the animation with
 * Actor_ChangeAnimationByInfo2.
 * FUN_00370a84 is mm's EnDs2n_Destroy, by the destroy slot of the actor's profile at 0x674E94 (named FUN_: other
 * functions share its code shape). It calls FUN_00370a8c, the function after it, where mm calls SkelAnime_Free. */
#include "game/actors/En_Ds2n/z_en_ds2n.h"

extern "C" {

static void EnDs2n_SetupIdle(EnDs2n* self) {
    self->blinkTimer = 20;
    self->blinkState = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnDs2nAnimationInfo, ENDS2N_ANIM_IDLE);
    self->actionFunc = EnDs2n_Idle;
}

void EnDs2n_Init(Actor* thisx, PlayState* play) {
    EnDs2n* self = (EnDs2n*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 0, 0, 0, 0);
    EnDs2n_SetupIdle(self);
}

void FUN_00370a84(Actor* thisx, PlayState* play) {
    EnDs2n* self = (EnDs2n*)thisx;

    FUN_00370a8c(&self->skelAnime, play);
}
}
