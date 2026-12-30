/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's func_8099177C turns by
 * mm's step times 2/3 (30 frames a second), stores playSpeed through FUN_004f7144 and updates the skeleton through
 * FUN_004cfab0; its clamps store 1.0f and -1.0f directly (mm's phi_f12 temporary would add a vmov the game lacks).
 * func_80990ED4, func_80991438 and func_80992FD4 are unchanged, with the animations by index. func_80992A74 scales
 * unk_2A0 for 30 frames a second from the s16 value of mm's expression (the game sign-extends it before converting).
 * func_80993018 updates the skeleton through FUN_004cfab0 (0x2FD96C); func_80990EAC, func_80990ED4 (with
 * func_80991438 in it), func_80993148 and func_80993350 are inlined in it.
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

void func_80990ED4(EnWf* self) {
    self->actor.child = NULL;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_APPEAR);
    func_80991438(self);
}

void func_80991438(EnWf* self) {
    self->collider2.base.acFlags |= AC_ON;
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_RUN, -4.0f);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.speed = 8.0f;
    self->actionFunc = func_8099149C;
}

void func_80992A74(EnWf* self, PlayState* play) {
    Player* player;
    f32 temp_f0;

    self->collider2.base.acFlags |= AC_ON;
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_RUN, -4.0f);
    player = GET_PLAYER(play);
    temp_f0 = Math_SinS((player->actor.shape.rot.y + self->unk_29A) - self->actor.yawTowardsPlayer);

    if (temp_f0 > 0.0f) {
        self->unk_29A = 0x3E80;
    } else if (temp_f0 < 0.0f) {
        self->unk_29A = -0x3E80;
    } else if (Rand_ZeroOne() > 0.5f) {
        self->unk_29A = 0x3E80;
    } else {
        self->unk_29A = -0x3E80;
    }

    self->actor.speed = 6.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(10.0f) + 5) * 3.0f / 2.0f + 0.5f;
    self->actionFunc = func_80992B8C;
}

void func_80992FD4(EnWf* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_WAIT, -4.0f);
    self->actionFunc = func_80993018;
}

void func_80993018(EnWf* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
        if (func_80990EAC(self)) {
            func_80990ED4(self);
        } else if (self->actor.child->xzDistToPlayer < (80.0f + self->unk_2A4)) {
            func_80993350(self);
        } else {
            s16 temp_v0 = Actor_WorldYawTowardActor(self->actor.child, &self->actor);
            s16 temp_v1 = BINANG_SUB(temp_v0 - self->actor.child->yawTowardsPlayer, 0x8000);

            if (ABS_ALT(temp_v1) > 0x800) {
                func_80993148(self);
            } else {
                Math_ScaledStepToS(&self->actor.shape.rot.y, BINANG_ROT180(temp_v0), 0x800);
            }
        }
    } else {
        func_80990ED4(self);
    }
}
}
