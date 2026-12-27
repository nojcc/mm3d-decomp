/* armcc 5.04 b82. FUN_0027b13c is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * FUN_0027b13c is mm's func_80993194, with its helpers inlined. `this` is `self`. */
#include "game/actors/En_Wf/z_en_wf.h"
#include "game/actors/Obj_Ice_Poly/z_obj_ice_poly.h"

extern "C" {

#ifdef NON_MATCHING
static void func_80990E4C(EnWf* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        func_80990C6C(self, play, 2);
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_WALK);
    }
}

static s32 func_80990EAC(EnWf* self) {
    ObjIcePoly* icePoly = (ObjIcePoly*)self->actor.child;

    if (icePoly->unk_148 < 200) {
        return true;
    }
    return false;
}

static void func_80990ED4(EnWf* self) {
    self->actor.child = NULL;
    FUN_004440e0(self);
}

static void func_809910F0(EnWf* self) {
    self->collider2.base.acFlags &= ~AC_ON;
    self->actor.speed = 0.0f;
    FUN_0046bf8c(&self->skelAnime, EN_WF_ANIM_REAR_UP_FALL_OVER, 0.5f, 0.0f, 7.0f, ANIMMODE_ONCE_INTERP, -5.0f);
    self->unk_2A0 = 8;
    self->actionFunc = FUN_002f9fd4;
}

static void func_80993350(EnWf* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_RUN, -4.0f);
    self->actionFunc = FUN_002fd3c8;
    self->actor.speed = 0.0f;
}

// ~21 words off. It matches with mm's helper func_80990ED4 written out in both places, which nothing shows the game
// has, which is steering (CONTRIBUTING section 6).
void FUN_0027b13c(EnWf* self, PlayState* play) {
    s16 sp36;

    FUN_004cfab0(&self->skelAnime);
    func_80990E4C(self, play);

    if (self->unk_295) {
        if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
            sp36 = Actor_WorldYawTowardActor(&self->actor, self->actor.child);
            if (func_80990EAC(self)) {
                func_80990ED4(self);
                return;
            }
            if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
                if (BINANG_SUB(sp36, self->actor.wallYaw) > 0) {
                    sp36 = self->actor.wallYaw - 0x4000;
                } else {
                    sp36 = self->actor.wallYaw + 0x4000;
                }
            }
            Math_SmoothStepToS(&self->actor.shape.rot.y, sp36, 10, 0x800, 16);
            self->actor.world.rot.y = self->actor.shape.rot.y;
            if (Actor_WorldDistXZToActor(&self->actor, self->actor.child) < (10.0f + self->unk_2A4)) {
                func_80993350(self);
            }
        } else {
            func_80990ED4(self);
        }
    } else {
        sp36 = FUN_004e81c4(&self->actor, &self->actor.home.pos);
        Math_SmoothStepToS(&self->actor.shape.rot.y, sp36, 10, 0x800, 16);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (FUN_00503b04(&self->actor, &self->actor.home.pos) < 40.0f) {
            func_809910F0(self);
        }
    }

    if (self->unk_2A2 == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
    }
}
#endif
}
