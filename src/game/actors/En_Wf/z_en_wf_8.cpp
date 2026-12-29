/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * func_809923E4, with func_80990854 and func_80992D6C inlined. `this` is `self`. MM3D's: a third collider gets the
 * material too (0x564CE8), the timer is 38 (0x564D78; mm's 25), and unk_1004 is set to 15 (0x564DA4). FUN_00553df0 is
 * mm's func_80992E0C. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

static void func_80990854(EnWf* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider2.base.colMaterial = COL_MATERIAL_HIT5;
        self->collider3.base.colMaterial = COL_MATERIAL_HIT5;
        self->unk_FAC.base.colMaterial = COL_MATERIAL_HIT5;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, WOLFOS_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    }
}

static void func_80992D6C(EnWf* self) {
    self->collider2.base.acFlags &= ~AC_ON;
    FUN_00515538(&self->skelAnime, EN_WF_ANIM_REAR_UP_FALL_OVER, -4.0f);
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.speed = -6.0f;
    }
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->unk_2A0 = 38;
    Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_DEAD);
    self->actionFunc = FUN_00553df0;
    self->unk_1004 = 15;
}

void func_809923E4(EnWf* self, PlayState* play) {
    if (self->unk_2A0 != 0) {
        self->unk_2A0--;
    }

    if (self->unk_2A0 == 0) {
        func_80990854(self, play);
        if (self->actor.colChkInfo.health == 0) {
            func_80992D6C(self);
        } else {
            func_80990948(play, self, true);
        }
    }
}
}
