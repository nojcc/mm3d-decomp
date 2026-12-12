/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rat/z_en_rat.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's 30 fps edits:
 * EnRat_Revive sets the play speed through FUN_00503620 (a one-store setter the game calls), checks its frames with
 * FUN_0022dc60(&skelAnime, frame, 2.0f / 3) (mm's Animation_OnFrame), rises 666.6667f a frame as mm's does, and
 * waits 225 frames (mm's 150). It inlines EnRat_SetupIdle (static), which plays the run animation by index with
 * FUN_00512ba4 and sets the speed to 2.0f * 2 / 3. EnRat_Explode's bomb spawn takes MM3D's extra argument 1.
 * EnRat_Idle walks at that same speed, asks FUN_0022dc60 about frame 0, and inlines EnRat_SetupSpottedPlayer.
 */
#include "game/actors/En_Bom/z_en_bom.h"
#include "game/actors/En_Rat/z_en_rat.h"

extern "C" {

static void EnRat_SetupIdle(EnRat* self) {
    FUN_00512ba4(&self->skelAnime, EN_RAT_ANIM_RUN);
    self->animLoopCounter = 5;
    self->actor.speed = 2.0f * 2 / 3;
    self->actionFunc = EnRat_Idle;
}

void EnRat_Revive(EnRat* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
        if (self->timer == 0) {
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.draw = EnRat_Draw;
            FUN_00503620(&self->skelAnime, 1.0f);
        }
    } else {
        Math_StepToF(&self->revivePosY, 0.0f, 666.6667f);
        if (FUN_0022dc60(&self->skelAnime, 2.0f, 2.0f / 3)) {
            func_800B1210(play, &self->actor.world.pos, &self->axisUp, &gZeroVec3f, 600, 100);
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        }

        if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3)) {
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            self->timer = 225;
            EnRat_SetupIdle(self);
        }
    }
}

void EnRat_Explode(EnRat* self, PlayState* play) {
    EnBom* bomb =
        (EnBom*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOM, self->actor.world.pos.x, self->actor.world.pos.y,
                            self->actor.world.pos.z, BOMB_EXPLOSIVE_TYPE_BOMB, 0, 0, BOMB_TYPE_BODY, 1);

    if (bomb != NULL) {
        bomb->timer = 0;
    }

    if (EN_RAT_GET_TYPE(&self->actor) == EN_RAT_TYPE_OVERWORLD) {
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x100);
    }

    self->actor.speed = 0.0f;
    self->actionFunc = EnRat_PostDetonation;
}

static void EnRat_SetupSpottedPlayer(EnRat* self) {
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    Animation_MorphToLoop(&self->skelAnime, EN_RAT_ANIM_SPOTTED, -5.0f);
    self->actor.speed = 0.0f;
    self->animLoopCounter = 3;
    self->actionFunc = EnRat_SpottedPlayer;
}

void EnRat_Idle(EnRat* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.speed = 2.0f * 2 / 3;
    if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BOMCHU_WALK);
        if (self->animLoopCounter != 0) {
            self->animLoopCounter--;
        }
    }

    if ((self->animLoopCounter == 0) && (Rand_ZeroOne() < 0.05f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BOMCHU_VOICE);
        self->animLoopCounter = 5;
    }

    if (!(player->stateFlags3 & PLAYER_STATE3_100) && (self->actor.xzDistToPlayer < self->attackRange) &&
        (Player_GetMask(play) != PLAYER_MASK_STONE) && Actor_IsFacingPlayer(&self->actor, 0x3800)) {
        EnRat_SetupSpottedPlayer(self);
    }
}

} // extern "C"
