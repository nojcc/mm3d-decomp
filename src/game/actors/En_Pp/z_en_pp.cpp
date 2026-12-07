/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pp/z_en_pp.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame count: the
 * ice holds its sound for 90 frames (mm's 60). EnPp_SetupCharge and EnPp_SetupIdle are static because MM3D inlines
 * them. EnPp_Jump: mm ends the jump when curFrame (read before SkelAnime_Update) reaches animEndFrame; MM3D asks
 * FUN_0022dc60 (Animation_OnFrame with its 2/3 step) whether animEndFrame is this frame, so curFrame is not read.
 * EnPp_Dead spawns its dust every 5 frames (mm's 3). */
#include "game/actors/En_Pp/z_en_pp.h"

extern "C" {

static void EnPp_SetupCharge(EnPp* self) {
    self->secondaryTimer = self->timer = 0;
    self->actionVar.isCharging = false;
    EnPp_ChangeAnim(self, EN_PP_ANIM_TURN_TO_FACE_PLAYER);
    self->action = EN_PP_ACTION_CHARGE;
    self->actionFunc = EnPp_Charge;
}

static void EnPp_SetupIdle(EnPp* self) {
    self->action = EN_PP_ACTION_IDLE;
    self->actionFunc = EnPp_Idle;
}

void EnPp_Jump(EnPp* self, PlayState* play) {
    s32 yawDiff;

    SkelAnime_Update(&self->skelAnime);

    if (self->chargesInStraightLines) {
        yawDiff = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.home.rot.y));
        self->targetRotY = self->actor.home.rot.y + 0x8000;
        if (yawDiff < 0x3000) {
            self->targetRotY = self->actor.home.rot.y;
        }

        EnPp_PointlessPosCheck(self);
    } else {
        self->targetRotY = self->actor.yawTowardsPlayer;
    }

    Math_SmoothStepToS(&self->actor.world.rot.y, self->targetRotY, 1, 0x1388, 0);
    if (!self->actionVar.hasLandedFromJump) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actionVar.hasLandedFromJump = true;
            EnPp_ChangeAnim(self, EN_PP_ANIM_LAND);
        }
    } else if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        EnPp_SetupIdle(self);
    }
}

void EnPp_StunnedOrFrozen(EnPp* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffTimer != 0) && (self->drawDmgEffTimer < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if ((self->secondaryTimer == 0) && (self->drawDmgEffTimer == 0)) {
        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_PP_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->drawDmgEffTimer = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }

        EnPp_SetupCharge(self);
    }
}

void EnPp_Dead(EnPp* self, PlayState* play) {
    Vec3f splashPos;
    WaterBox* waterBox;
    f32 waterSurface;
    s32 isUnderWater;
    s32 i;

    SkelAnime_Update(&self->skelAnime);
    self->actor.world.rot.y += 0x3000;
    waterSurface = self->actor.world.pos.y - 30.0f;
    if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
        (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
        if (self->drawDmgEffTimer == 0) {
            return;
        }

        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_PP_BODYPART_MAX, 2, 0.7f, 0.4f);
        self->drawDmgEffTimer = 0;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    }

    if (self->secondaryTimer == 0) {
        EnPp_SpawnDust(self, play);
        self->secondaryTimer = 5;
    }

    isUnderWater = false;
    if ((self->action == EN_PP_ACTION_DEAD) &&
        (BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                          &waterSurface, &waterBox))) {
        if (self->actor.world.pos.y < waterSurface) {
            for (i = 0; i < 5; i++) {
                Math_Vec3f_Copy(&splashPos, &self->actor.world.pos);
                splashPos.x += Rand_CenteredFloat(10 + (5 * i));
                splashPos.z += Rand_CenteredFloat(40 + (5 * i));
                EffectSsGSplash_Spawn(play, &splashPos, NULL, NULL, 0, (Rand_ZeroOne() * 100.0f) + 400.0f);
            }

            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 50, NA_SE_EV_BOMB_DROP_WATER);
            isUnderWater = true;
        }
    }

    if (self->chargesInStraightLines) {
        Math_ApproachF(&self->actor.world.pos.x, self->targetPos.x, 0.5f, 25.0f);
        Math_ApproachF(&self->actor.world.pos.z, self->targetPos.z, 0.5f, 25.0f);
    }

    if ((self->action == EN_PP_ACTION_DEAD) && (isUnderWater || (self->timer == 1))) {
        self->action = EN_PP_ACTION_SPAWN_BODY_PARTS;
    }

    if (self->action == EN_PP_ACTION_DONE_SPAWNING_BODY_PARTS) {
        if (EN_PP_GET_TYPE(&self->actor) == EN_PP_TYPE_UNMASKED) {
            Item_DropCollectibleRandom(play, NULL, &self->actor.world.pos, 0x70);
        } else {
            Item_DropCollectibleRandom(play, NULL, &self->actor.world.pos, 0xE0);
        }

        Actor_Kill(&self->actor);
    }
}
}
