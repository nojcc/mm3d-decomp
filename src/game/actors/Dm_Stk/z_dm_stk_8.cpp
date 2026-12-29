/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c.
 * DmStk_ClockTower_Idle, with DmStk_ClockTower_AdjustHeightAndRotation inlined. `this` is `self`; FUN_003422c8 stands
 * where mm has DmStk_ClockTower_DeflectHit. MM3D's: it does nothing while FUN_00515af4 is true (0x3BE32C), and it plays
 * a sound (0x3BE3E4). */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

// mm's DmStk_ClockTower_AdjustHeightAndRotation.
static inline void DmStk_ClockTower_AdjustHeightAndRotation(DmStk* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 sin;

    self->unk_CF2 += 0x4B0;
    sin = Math_SinS(self->unk_CF2) * 10.0f;
    Math_SmoothStepToF(&self->actor.world.pos.y, 160.0f + sin, 0.2f, 1.0f, 0.0001f);

    self->actor.world.rot.y = Actor_WorldYawTowardActor(&self->actor, &player->actor);
    self->actor.shape.rot.y = self->actor.world.rot.y;

    self->actor.world.rot.x = 0x1B58;
    self->actor.shape.rot.x = self->actor.world.rot.x;
}

void DmStk_ClockTower_Idle(DmStk* self, PlayState* play) {
    if (play->csCtx.state == CS_STATE_IDLE && !FUN_00515af4(play)) {
        DmStk_ClockTower_AdjustHeightAndRotation(self, play);
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;

        if (self->animIndex == SK_ANIM_CALL_DOWN_MOON_LOOP) {
            self->actor.lockOnArrowOffset = 3100.0f;
        } else {
            self->actor.lockOnArrowOffset = 200.0f;
        }

        if ((self->collider.base.acFlags & AC_HIT) && (self->actor.colChkInfo.damageEffect == 0xF)) {
            self->hasBeenHit = true;
            self->actionFunc = FUN_003422c8;
        }
        Audio_PlaySfx_2(0x1000449);
    }
}
}
