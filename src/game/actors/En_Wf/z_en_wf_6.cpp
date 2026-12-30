/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * The wolfos around an ice block, with func_80990E4C, func_80990EAC, func_809910F0, func_80993148 and func_80993350
 * inlined. `this` is `self`. func_80990ED4 is called out of line (0x2FD444, 0x2C37E0), so these are in a file without
 * it, where armcc cannot inline it. The shared helpers are static inline in z_en_wf.h. MM3D's:
 * - SkelAnime_Update is FUN_004cfab0 (0x2FD3DC, 0x2C3778, 0x27B154), func_80990E4C's Animation_OnFrame is FUN_004cfac0
 *   with the rate 2.0f / 3 (0x2FD3EC, 0x2C3788, 0x27B164) and Animation_Change is FUN_0046bf8c (0x27B310); the
 *   animations are numbers.
 * - func_80993194 and func_809933A0 have unk_2A4 first in the products with the sine and cosine (0x2FD4EC, 0x2FD510,
 *   0x2C3840, 0x2C3868). Their locals are declared in the branch that uses them, as mm's func_80993018 has them: the
 *   last call is a tail call (0x2FD578, 0x2C38B4), so the yaw whose address is taken is out of scope by then.
 * - func_8099357C turns home with FUN_004e81c4 and FUN_00503b04 for mm's Actor_WorldYawTowardPoint and
 *   Actor_WorldDistXZToPoint (0x27B2A4, 0x27B2D0).
 * - func_809910F0's unk_2A0 is 8 (0x27B314; mm's 5), and its action FUN_002f9fd4 is mm's func_80991174. It is
 *   external as in mm (symbols/removed.csv). */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

void func_809910F0(EnWf* self) {
    self->collider2.base.acFlags &= ~AC_ON;
    self->actor.speed = 0.0f;
    FUN_0046bf8c(&self->skelAnime, EN_WF_ANIM_REAR_UP_FALL_OVER, 0.5f, 0.0f, 7.0f, ANIMMODE_ONCE_INTERP, -5.0f);
    self->unk_2A0 = 8;
    self->actionFunc = FUN_002f9fd4;
}

void func_80993194(EnWf* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    func_80990E4C(self, play);

    if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
        if (func_80990EAC(self)) {
            func_80990ED4(self);
        } else if (self->actor.child->xzDistToPlayer < (80.0f + self->unk_2A4)) {
            func_80993350(self);
        } else {
            s16 sp36;
            s16 sp34;
            s16 sp32;

            sp36 = Actor_WorldYawTowardActor(self->actor.child, &self->actor);
            sp34 = Math_SmoothStepToS(&sp36, BINANG_ROT180(self->actor.child->yawTowardsPlayer), 10, self->unk_29C, 16);
            self->actor.world.pos.x = (self->unk_2A4 * Math_SinS(sp36)) + self->actor.child->world.pos.x;
            self->actor.world.pos.z = (self->unk_2A4 * Math_CosS(sp36)) + self->actor.child->world.pos.z;
            if (sp34 < -0x800) {
                sp32 = sp36 - 0x4000;
            } else if (sp34 > 0x800) {
                sp32 = sp36 + 0x4000;
            } else {
                sp32 = sp36 + 0x8000;
                func_80992FD4(self);
            }
            Math_ScaledStepToS(&self->actor.shape.rot.y, sp32, 0x800);
        }
    } else {
        func_80990ED4(self);
    }

    if (self->unk_2A2 == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
    }
}

void func_809933A0(EnWf* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    func_80990E4C(self, play);

    if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
        if (func_80990EAC(self)) {
            func_80990ED4(self);
        } else {
            s16 sp2E;
            s16 sp2C;
            s16 phi_a1;

            sp2E = Actor_WorldYawTowardActor(self->actor.child, &self->actor);
            Math_ScaledStepToS(&sp2E, self->actor.child->yawTowardsPlayer, self->unk_29C >> 2);
            sp2C = sp2E - self->actor.child->yawTowardsPlayer;
            self->actor.world.pos.x = (self->unk_2A4 * Math_SinS(sp2E)) + self->actor.child->world.pos.x;
            self->actor.world.pos.z = (self->unk_2A4 * Math_CosS(sp2E)) + self->actor.child->world.pos.z;
            if (sp2C > 0) {
                phi_a1 = sp2E - 0x4000;
            } else {
                phi_a1 = sp2E + 0x4000;
            }
            Math_ScaledStepToS(&self->actor.shape.rot.y, phi_a1, 0x800);
            if (ABS_ALT(sp2C) < 0x3000) {
                func_80991438(self);
            }
        }
    } else {
        func_80990ED4(self);
    }

    if (self->unk_2A2 == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
    }
}

void func_8099357C(EnWf* self, PlayState* play) {
    s16 sp2E;

    FUN_004cfab0(&self->skelAnime);
    func_80990E4C(self, play);

    if (self->unk_295) {
        if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
            sp2E = Actor_WorldYawTowardActor(&self->actor, self->actor.child);
            if (func_80990EAC(self)) {
                self->actor.child = NULL;
                func_80991738(self);
                return;
            }

            if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
                if (BINANG_SUB(sp2E, self->actor.wallYaw) > 0) {
                    sp2E = self->actor.wallYaw - 0x4000;
                } else {
                    sp2E = self->actor.wallYaw + 0x4000;
                }
            }

            Math_SmoothStepToS(&self->actor.shape.rot.y, sp2E, 10, 0x800, 0x10);
            self->actor.world.rot.y = self->actor.shape.rot.y;

            if (Actor_WorldDistXZToActor(&self->actor, self->actor.child) < (self->unk_2A4 + 10.0f)) {
                func_80993148(self);
            }
        } else {
            self->actor.child = NULL;
            func_80991738(self);
        }
    } else {
        Math_SmoothStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &self->actor.home.pos), 10, 0x800,
                           0x10);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (FUN_00503b04(&self->actor, &self->actor.home.pos) < 40.0f) {
            func_809910F0(self);
        }
    }

    if (self->unk_2A2 == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
    }
}
}
