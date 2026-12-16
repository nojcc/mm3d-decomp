/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's func_8099177C turns by
 * mm's step times 2/3 (30 frames a second), stores playSpeed through FUN_004f7144 and updates the skeleton through
 * FUN_004cfab0; its clamps store 1.0f and -1.0f directly (mm's phi_f12 temporary would add a vmov the game lacks).
 * func_80991438 is unchanged, with the run animation by index.
 */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

#ifdef NON_MATCHING
// 15 words off, VFP registers only: the game loads 0.25f and 2.0f into s1 and the angles into s2 and s3, armcc the
// other way round.
void func_8099177C(EnWf* self, PlayState* play) {
    s16 temp_v0;
    s16 phi_v1;
    f32 phi_f2;

    if (!func_8099408C(play, self) && !func_80990948(play, self, false)) {
        temp_v0 = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;
        if (temp_v0 > 0) {
            phi_v1 = (temp_v0 * 0.25f) + 2000.0f;
        } else {
            phi_v1 = (temp_v0 * 0.25f) - 2000.0f;
        }

        self->actor.shape.rot.y +=
            (phi_v1 > 0) ? (s32)(phi_v1 * 2.0f / 3.0f + 0.5f) : (s32)(phi_v1 * 2.0f / 3.0f - 0.5f);
        self->actor.world.rot.y = self->actor.shape.rot.y;

        if (temp_v0 > 0) {
            phi_f2 = phi_v1 * 0.5f;
            if (phi_f2 > 1.0f) {
                phi_f2 = 1.0f;
            }
        } else {
            phi_f2 = phi_v1 * 0.5f;
            if (phi_f2 < -1.0f) {
                phi_f2 = -1.0f;
            }
        }

        FUN_004f7144(&self->skelAnime, -phi_f2);
        FUN_004cfab0(&self->skelAnime);

        if (Actor_IsFacingPlayer(&self->actor, 0x1555)) {
            if (Rand_ZeroOne() > 0.8f) {
                func_80991948(self);
            } else {
                func_80991438(self);
            }
        }
        if (self->unk_2A2 == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
        }
    }
}
#endif

void func_80991438(EnWf* self) {
    self->collider2.base.acFlags |= AC_ON;
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_RUN, -4.0f);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.speed = 8.0f;
    self->actionFunc = func_8099149C;
}
}
