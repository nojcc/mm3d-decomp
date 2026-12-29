/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * func_80C0D10C, with func_80C0CA28 inlined. `this` is `self`. MM3D's: the end of the animation is tested by
 * FUN_0022dc60 at 2/3 speed (0x277DD4), the speed is cleared before unk_02A4 (0x277E08), velocity.y is 2/3 of mm's
 * (0x277E1C), and the sound 0x1000713 is one more than mm's NA_SE_EN_KITA_ATTACK_W gives. */
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

static void func_80C0CA28(EnBsb* self, PlayState* play) {
    self->actor.speed = 0.0f;
    self->unk_02A4 = 0;

    Actor_PlaySfx(&self->actor, 0x1000713);

    self->actor.velocity.y = 85.0f * 2.0f / 3.0f;
    self->actor.gravity = -8.0f;

    EnBsb_ChangeAnim(self, 11, -2.0f);
    Actor_SpawnFloorDustRing(play, &self->actor, &self->unk_0304, 5.0f, 10, 8.0f, 1000, 100, true);
    Actor_SpawnFloorDustRing(play, &self->actor, &self->unk_02F8, 5.0f, 10, 8.0f, 1000, 100, true);
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);

    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->unk_02B4 = 5;
    self->actionFunc = func_80C0CB3C;
}

void func_80C0D10C(EnBsb* self, PlayState* play) {
    if (((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
         (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) &&
        (self->drawDmgEffTimer != 0)) {
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, ENBSB_BODYPART_MAX, 2,
                              self->drawDmgEffFrozenSteamScale, 0.4f);
        self->drawDmgEffTimer = 0;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    }

    func_80C0B31C(play, self, &self->unk_0304);
    func_80C0B31C(play, self, &self->unk_02F8);

    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        if ((self->actor.world.pos.z > -1300.0f) || (self->actor.colChkInfo.health < 10)) {
            func_80C0CA28(self, play);
        } else {
            func_80C0C86C(self);
        }
    }
}
}
