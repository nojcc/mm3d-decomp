/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso/z_en_jso.c: EnJso_Reappear, which
 * calls EnJso_SetupCirclePlayer (z_en_jso.cpp) out of line, where armcc would inline it in one unit. Body as mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: a defeated Garo freezes the player for 5 frames
 * (mm's 3), the dust spawns when gameplayFrames % 12 is 0 (mm's % 8) and the current frame is read with
 * FUN_004ab850. EnJso_SetupFallDownAndTalk is static: MM3D inlines it (z_en_jso.cpp has its own for EnJso_Dead). */
#include "game/actors/En_Jso/z_en_jso.h"

extern "C" {

static void EnJso_SetupFallDownAndTalk(EnJso* self, PlayState* play) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_FALL_DOWN);
    self->textIndex = 2;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_NPC);
    self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
    self->action = EN_JSO_ACTION_FALL_DOWN_AND_TALK;
    self->actionFunc = EnJso_FallDownAndTalk;
}

void EnJso_Reappear(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if (self->actor.colChkInfo.health <= 0) {
        Player* player = GET_PLAYER(play);

        player->actor.freezeTimer = 5;
    }

    Math_ApproachF(&self->actor.shape.shadowScale, 16.0f, 0.4f, 4.0f);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xBB8, 0x14);

    if ((play->gameplayFrames % 12) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f,
                                 500, 10, true);
    }

    if (curFrame >= self->animEndFrame) {
        self->actor.gravity = -3.0f;
        if (self->actor.colChkInfo.health > 0) {
            self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
            EnJso_SetupCirclePlayer(self, play);
        } else {
            EnJso_SetupFallDownAndTalk(self, play);
        }
    }
}
}
