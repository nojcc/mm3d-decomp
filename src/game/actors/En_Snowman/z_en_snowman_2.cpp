/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Snowman/z_en_snowman.c:
 * EnSnowman_SetupSplitDoNothing, which MM3D calls out of line from EnSnowman_Melt (z_en_snowman.cpp); in one unit with
 * it, armcc inlines it there. Body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * EnSnowman_SetupKill is static: MM3D inlines it, for the parent and the child. EnSnowman_Kill only calls Actor_Kill,
 * the function after it, and armlink's --branchnop made that tail call a NOP.
 * EnSnowman_ThrowSnowball is here because it calls EnSnowman_SetupReadySnowball out of line, which armcc inlines in
 * z_en_snowman.cpp. It updates the skeleton with FUN_004cfab0, checks its frame with FUN_004cfac0(skel, frame, 2/3),
 * passes Actor_Spawn MM3D's last argument 1, and inlines EnSnowman_SetupIdle (static here and in z_en_snowman.cpp),
 * which idles for 90 frames (mm's 60).
 * EnSnowman_SetupMoveSnowPile is here, out of line for its callers in z_en_snowman.cpp, and EnSnowman_CreateSplitEeno
 * with it, as MM3D inlines it there. It sets draw before scale.y and the timer before speed (mm: scale.y, speed, draw,
 * timer), and the collider's float radius and height from (s16) values. EnSnowman_CreateSplitEeno sets eenoScale and
 * combineState right after Actor_SetScale (mm: after the rotation and before health, eenoScale after health) and gives
 * the combine 900 frames (mm's 600, scaled to 30 frames a second).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Snowman/z_en_snowman.h"

extern "C" {

static void EnSnowman_SetupKill(EnSnowman* self) {
    self->collider.base.acFlags &= ~(AC_ON | AC_HIT);
    self->collider.base.ocFlags1 &= ~(OC1_ON | OC1_HIT);
    self->actionFunc = EnSnowman_Kill;
}

void EnSnowman_Kill(EnSnowman* self, PlayState* play) {
    Actor_Kill(&self->actor);
}

void EnSnowman_SetupSplitDoNothing(EnSnowman* self) {
    self->collider.base.acFlags &= ~AC_HIT;
    self->collider.base.acFlags &= ~AC_HIT;
    self->actor.draw = NULL;
    if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
        self->combineState = EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION;
    }

    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_UPDATE_CULLING_DISABLED);
    if ((self->actor.parent != NULL) && (((EnSnowman*)self->actor.parent)->actionFunc == FUN_00251184)) {
        if ((self->actor.child != NULL) && (((EnSnowman*)self->actor.child)->actionFunc == FUN_00251184)) {
            EnSnowman_SetupKill((EnSnowman*)self->actor.parent);
            EnSnowman_SetupKill((EnSnowman*)self->actor.child);
            Actor_Kill(&self->actor);
        }
    }

    self->actionFunc = FUN_00251184;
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

#ifdef NON_MATCHING
// The game computes the radius in s2 and the height in s1 and stores them with two vstr; armcc takes s0 and s1 and
// stores them with one vstmia.
void EnSnowman_SetupMoveSnowPile(EnSnowman* self) {
    Animation_PlayLoop(&self->snowPileSkelAnime, &gEenoSnowPileMoveAnim);
    self->actor.draw = EnSnowman_DrawSnowPile;
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
    self->work.timer = 60;
    self->actor.speed = 2.0f;
    self->collider.dim.radius = (s16)(self->eenoScale * 30.0f);
    self->collider.dim.height = (s16)(self->eenoScale * 10.0f);
    self->turningOnSteepSlope = false;
    self->actionFunc = EnSnowman_MoveSnowPile;
}
#endif

void EnSnowman_CreateSplitEeno(EnSnowman* self, Vec3f* basePos, s32 yRot) {
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_SetScale(&self->actor, 0.01f);
    self->eenoScale = 1.0f;
    self->combineState = EN_SNOWMAN_COMBINE_STATE_NONE;
    self->actor.shape.rot.y = yRot;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.colChkInfo.health = 2;
    self->actor.world.pos.x = (Math_SinS(yRot) * 40.0f) + basePos->x;
    CopyF32(&self->actor.world.pos.y, &basePos->y);
    self->actor.world.pos.z = (Math_CosS(yRot) * 40.0f) + basePos->z;
    self->combineTimer = 900;
    self->actor.params = EN_SNOWMAN_TYPE_SPLIT;
    self->actor.flags &= ~ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    self->collider.base.ocFlags1 |= OC1_ON;
    self->collider.base.acFlags &= ~AC_ON;
    EnSnowman_SetupMoveSnowPile(self);
}
}
