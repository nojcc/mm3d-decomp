/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * `this` is `self` in C++ as in zeldaret/oot3d; func_80BFE524 is static here because MM3D inlines it. */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

#ifdef NON_MATCHING
// EnBomjima_Update with func_80BFE524, which it inlines: 12 words off, the registers of the actor's second copy and
// of play swapped (r7 and r8).
static void func_80BFE524(EnBomjima* self) {
    if ((self->animIndex == ENBOMJIMA_ANIM_WALK) &&
        (FUN_004cfac0(&self->skelAnime, 9.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 10.0f, 2.0f / 3) ||
         FUN_004cfac0(&self->skelAnime, 17.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 18.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_WALK);
    }

    if ((self->animIndex == ENBOMJIMA_ANIM_RUN) &&
        (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3) ||
         FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_WALK);
    }

    if ((self->animIndex == ENBOMJIMA_ANIM_JUMP) && FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_LAND);
    }

    if ((self->animIndex == ENBOMJIMA_ANIM_SURPRISE) && FUN_004cfac0(&self->skelAnime, 8.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_LAND);
    }
}

// MM3D's: the flag at 0xBD2 cleared first, the blink's interval scaled to 30 frames a second, no culling distance,
// and the ground check skipped while the actor rests weightless on the ground.
void EnBomjima_Update(Actor* thisx, PlayState* play) {
    EnBomjima* self = (EnBomjima*)thisx;

    self->unk_BD2 = false;

    if (self->unk_2BE != 0) {
        self->unk_2BE--;
    }

    if (self->unk_2C2 != 0) {
        self->unk_2C2--;
    }

    if (self->unk_2C0 != 0) {
        self->unk_2C0--;
    }

    if (self->unk_2C6 != 0) {
        self->unk_2C6--;
    }

    if (self->cutsceneTimer != 0) {
        self->cutsceneTimer--;
    }

    FUN_004cfab0(&self->skelAnime);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    func_80BFE524(self);
    Actor_SetFocus(thisx, 20.0f);
    self->actionFunc(self, play);
    Actor_MoveWithGravity(thisx);
    Math_SmoothStepToS(&self->unk_28A, self->unk_290, 1, 0x1388, 0);
    Math_SmoothStepToS(&self->unk_288, self->unk_28E, 1, 0x3E8, 0);
    Math_SmoothStepToS(&self->unk_294, self->unk_29A, 1, 0x3E8, 0);

    if (self->unk_2E2 != 0) {
        self->unk_2E2--;
    }
    if (self->unk_2E2 == 0) {
        self->unk_2E0++;
        if (self->unk_2E0 > 2) {
            self->unk_2E0 = 0;
            self->unk_2E2 = (TRUNCF_BINANG(Rand_ZeroFloat(60.0f)) + 20) * 3.0f * 0.5f + 0.5f;
        }
    }

    if (!self->unk_BD2 && self->unk_BD3 && (self->actor.gravity == 0.0f)) {
        self->actor.gravity = 0.0f;
    } else {
        Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 50.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 |
                                    UPDBGCHECKINFO_FLAG_10);
        self->unk_BD3 = true;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.gravity = 0.0f;
            self->actor.velocity.y = 0.0f;
        } else if (self->unk_BD2) {
            self->actor.gravity = -3.0f;
        }
    }
    Collider_UpdateCylinder(thisx, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif
}
