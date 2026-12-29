/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * func_80992B8C, with func_80990E4C inlined. `this` is `self`. MM3D's: the wait is scaled by 3 / 2 and rounded, from
 * an s16 (0x305DB0), and the animation's frame is tested at a rate of 2 / 3 (0x305E4C). */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

#ifdef NON_MATCHING
// About 41 words off.
static void func_80990E4C(EnWf* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        func_80990C6C(self, play, 2);
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_WALK);
    }
}

void func_80992B8C(EnWf* self, PlayState* play) {
    s32 sp28;
    s32 sp2C;
    Player* player = GET_PLAYER(play);

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer + self->unk_29A, 0x7D0);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        sp2C = BINANG_SUB((self->actor.wallYaw - self->actor.yawTowardsPlayer), self->unk_29A);
        if (ABS_ALT(sp2C) > 0x2EE0) {
            self->unk_29A = -self->unk_29A;
        }
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    FUN_004cfab0(&self->skelAnime);

    if (!func_80990948(play, self, false)) {
        self->unk_2A0--;
        if (self->unk_2A0 == 0) {
            sp28 = ABS_ALT(BINANG_SUB(player->actor.shape.rot.y, self->actor.yawTowardsPlayer));
            if (sp28 >= 0x3A98) {
                FUN_0030b5d0(self);
                self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(3.0f) + 1) * 3.0f * 0.5f + 0.5f;
            } else {
                self->actor.world.rot.y = self->actor.shape.rot.y;
                if ((self->actor.xzDistToPlayer <= 80.0f) && !Actor_OtherIsTargeted(play, &self->actor) &&
                    (((play->gameplayFrames % 4) == 0) || (sp28 < 0x38E0))) {
                    FUN_002ff744(self);
                } else {
                    func_80991438(self);
                }
            }
        }

        func_80990E4C(self, play);

        if (self->unk_2A2 == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
        }
    }
}
#endif
}
