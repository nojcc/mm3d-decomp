/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Snowman/z_en_snowman.c:
 * EnSnowman_SetupSplitDoNothing, which MM3D calls out of line from EnSnowman_Melt (z_en_snowman.cpp); in one unit with
 * it, armcc inlines it there. Body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * EnSnowman_SetupKill is static: MM3D inlines it, for the parent and the child.
 * EnSnowman_ThrowSnowball is here because it calls EnSnowman_SetupReadySnowball out of line, which armcc inlines in
 * z_en_snowman.cpp. It updates the skeleton with FUN_004cfab0, checks its frame with FUN_004cfac0(skel, frame, 2/3),
 * passes Actor_Spawn MM3D's last argument 1, and inlines EnSnowman_SetupIdle (static here and in z_en_snowman.cpp),
 * which idles for 90 frames (mm's 60).
 */
#include "game/actors/En_Snowman/z_en_snowman.h"

extern "C" {

static void EnSnowman_SetupKill(EnSnowman* self) {
    self->collider.base.acFlags &= ~(AC_ON | AC_HIT);
    self->collider.base.ocFlags1 &= ~(OC1_ON | OC1_HIT);
    self->actionFunc = EnSnowman_Kill;
}

void EnSnowman_SetupSplitDoNothing(EnSnowman* self) {
    self->collider.base.acFlags &= ~AC_HIT;
    self->collider.base.acFlags &= ~AC_HIT;
    self->actor.draw = NULL;
    if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
        self->combineState = EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION;
    }

    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_UPDATE_CULLING_DISABLED);
    if ((self->actor.parent != NULL) && (((EnSnowman*)self->actor.parent)->actionFunc == EnSnowman_SplitDoNothing)) {
        if ((self->actor.child != NULL) && (((EnSnowman*)self->actor.child)->actionFunc == EnSnowman_SplitDoNothing)) {
            EnSnowman_SetupKill((EnSnowman*)self->actor.parent);
            EnSnowman_SetupKill((EnSnowman*)self->actor.child);
            Actor_Kill(&self->actor);
        }
    }

    self->actionFunc = EnSnowman_SplitDoNothing;
}

static void EnSnowman_SetupIdle(EnSnowman* self) {
    Animation_PlayLoop(&self->skelAnime, &gEenoIdleAnim);
    self->work.timer = 90;
    self->actionFunc = EnSnowman_Idle;
}

void EnSnowman_ThrowSnowball(EnSnowman* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 params;

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x1000);
    if (FUN_004cfab0(&self->skelAnime)) {
        if ((self->work.snowballsToThrowBeforeIdling != 0) && (Player_GetMask(play) != PLAYER_MASK_STONE) &&
            !(player->stateFlags1 & PLAYER_STATE1_800000)) {
            EnSnowman_SetupReadySnowball(self);
        } else {
            self->work.snowballsToThrowBeforeIdling = 0;
            EnSnowman_SetupIdle(self);
        }
    } else if (FUN_004cfac0(&self->skelAnime, self->fwork.frameToThrowSnowball, 2.0f / 3.0f)) {
        self->isHoldingSnowball = false;
        if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
            params = EN_SNOWMAN_TYPE_LARGE_SNOWBALL;
            Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_THROW);
        } else {
            params = EN_SNOWMAN_TYPE_SMALL_SNOWBALL;
            Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_MINI_THROW);
        }

        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_SNOWMAN, self->snowballPos.x, self->snowballPos.y,
                    self->snowballPos.z, 0, self->actor.yawTowardsPlayer, 0, params, 1);
    }
}
}
