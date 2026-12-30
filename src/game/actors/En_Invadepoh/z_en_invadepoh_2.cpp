/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.c.
 * FUN_004af9b8 (0x4AF9B8), mm's EnInvadepoh_Dog_Bark, which FUN_003beb18 (mm's EnInvadepoh_Dog_Run) sets as the action
 * (0x3BECF4). FUN_004cfac0 is Animation_OnFrame with the play speed. EnInvadepoh_Dog_SetupRun is called here, as in the
 * game (0x4AFAA4); in z_en_invadepoh.cpp, without EnInvadepoh_Dog_Run, it would be inlined. */
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

#ifdef NON_MATCHING
// 5 words off: play and the constant 100 are in each other's registers (0x4AF9C0, 0x4AF9F0). It matches with
// EnInvadepoh_Dog_Move written out, which nothing in the game shows, so that form is ruled out.
void FUN_004af9b8(EnInvadepoh* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    Math_SmoothStepToS(&self->actor.world.rot.y,
                       Actor_WorldYawTowardActor(&self->actor, &D_00679F58.closestAlienThreat->actor), 5, 0x1388, 0x64);
    EnInvadepoh_Dog_Move(self, play);

    if (FUN_004cfac0(&self->skelAnime, 13.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 19.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_ANG_BARK);
    }

    if (self->isAnimFinished) {
        EnInvadepoh_Dog_SetupRun(self);
    }
}
#endif
}
