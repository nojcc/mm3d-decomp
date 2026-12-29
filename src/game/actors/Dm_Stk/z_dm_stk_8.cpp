/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c.
 * DmStk_ClockTower_Idle, with DmStk_ClockTower_AdjustHeightAndRotation inlined. `this` is `self`; FUN_003422c8 stands
 * where mm has DmStk_ClockTower_DeflectHit. MM3D's: it does nothing while FUN_00515af4 is true (0x3BE32C), and it plays
 * a sound (0x3BE3E4).
 * DmStk_ClockTower_IdleWithOcarina (0x3818AC, NON_MATCHING) inlines the same helper. MM3D's: Tatl's message waits past
 * 1200 frames (mm's 800), a Deku bubble that hits gets unk_2F5 set, and a sound plays. */
#include "game/actors/Dm_Stk/z_dm_stk.h"
#include "game/actors/En_Arrow/z_en_arrow.h"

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

#ifdef NON_MATCHING
// About 19 words off: the registers of the actor and the play state.
void DmStk_ClockTower_IdleWithOcarina(DmStk* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (play->csCtx.state == CS_STATE_IDLE) {
        DmStk_ClockTower_AdjustHeightAndRotation(self, play);
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->tatlMessageTimer++;
        if (self->tatlMessageTimer > 1200) {
            self->tatlMessageTimer = 0;
            if (!(player->stateFlags2 & PLAYER_STATE2_USING_OCARINA)) {
                // Why are you just standing around?
                Message_StartTextbox(play, 0x2014, &self->actor);
            }
        }

        if ((self->collider.base.acFlags & AC_HIT) && (self->actor.colChkInfo.damageEffect == 0xF)) {
            self->hasBeenHit = true;
            self->actionFunc = DmStk_ClockTower_StartDropOcarinaCutscene;
            if ((self->collider.base.ac != NULL) && (self->collider.base.ac->id == ACTOR_EN_ARROW) &&
                (self->collider.base.ac->params == ARROW_TYPE_DEKU_BUBBLE)) {
                ((EnArrow*)self->collider.base.ac)->unk_2F5 = 1;
            }
        }
        Audio_PlaySfx_2(0x1000449);
    }
}
#endif
}
