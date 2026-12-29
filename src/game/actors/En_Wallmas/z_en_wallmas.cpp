/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the player, which
 * EnWallmas_WaitForProximity reads as the Actor it is rather than through GET_PLAYER's cast to Player, and MM3D's:
 * SkelAnime_Update is FUN_004cfab0, Animation_OnFrame FUN_004cfac0 with its 2/3 step, skelAnime.unk_3C.curFrame is read
 * through FUN_004ab850, and the animations are indices (Animation_Change is FUN_0046bf8c, with
 * Animation_GetLastFrame FUN_00240c0c; Animation_PlayOnceSetSpeed FUN_00516e28; Animation_MorphToPlayOnce
 * FUN_00515538; Animation_PlayOnce FUN_0050f550). EnWallmas_SetupReturnToCeiling, EnWallmas_ProximityOrSwitchInit,
 * EnWallmas_SetupWalk, EnWallmas_ThawIfFrozen, EnWallmas_SetupDamage, EnWallmas_SetupStand,
 * EnWallmas_SetupJumpToCeiling, EnWallmas_SetupCooldown and EnWallmas_SetupDie are static: MM3D inlines them.
 * MM3D's EnWallmas_SetupJumpToCeiling and EnWallmas_SetupCooldown set actionFunc before speed (and SetupCooldown
 * before world.rot.y); func_800B3030 takes MM3D's extra argument, 11; EnWallmas_WaitForSwitchFlag's timer is 121
 * (mm 81). MM3D's
 * EnWallmas_SetupReturnToCeiling clears speed before the timer and plays animation 12 at 1.0f (mm's jump at 3.0f);
 * EnWallmas_ReturnToCeiling rises 20.0f a frame (mm 30.0f) and adds 14 to the timer (mm 9);
 * EnWallmas_SetupDamage's color filter is 160 for 21 frames (mm 255 for 20). EnWallmas_JumpToCeiling (0x33673C)
 * and EnWallmas_Cooldown (0x3BB768) are byte-identical in the game, as in mm; EnWallmas_Walk's literal pool
 * names the first and EnWallmas_Damage's the second.
 * EnWallmas_Destroy frees the skeleton (FUN_001fd148) and the model (func_0048E654) after mm's body (MM3D only); its
 * Collider_DestroyCylinder call is the game's `mov r0, #1` (armlink's --inline).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Encount1/z_en_encount1.h"
#include "game/actors/En_Wallmas/z_en_wallmas.h"

extern "C" {

void EnWallmas_WaitForProximity(EnWallmas* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if (Math_Vec3f_DistXZ(&self->actor.home.pos, &player->world.pos) < self->detectionRadius) {
        EnWallmas_TimerInit(self, play);
    }
}

void EnWallmas_Die(EnWallmas* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.0015f)) {
        Actor_SetScale(&self->actor, 0.01f);
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x90);
        Actor_Kill(&self->actor);
    }

    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
}

#define NA_SE_EN_FALL_AIM 0x10004F8
#define NA_SE_EN_FALL_UP 0x10004F9
#define NA_SE_EN_FALL_CATCH 0x10004FA
#define NA_SE_VO_LI_TAKEN_AWAY 0x1000805

static void EnWallmas_SetupWalk(EnWallmas* self) {
    FUN_00516e28(&self->skelAnime, WALLMASTER_ANIM_WALK, 3.0f);
    self->actor.speed = 3.0f;
    self->actionFunc = EnWallmas_Walk;
}

void EnWallmas_Stand(EnWallmas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        EnWallmas_SetupWalk(self);
    }

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer + 0x8000, 0xB6);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}

void EnWallmas_JumpToCeiling(EnWallmas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        EnWallmas_SetupReturnToCeiling(self);
    }
}

void EnWallmas_Cooldown(EnWallmas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        EnWallmas_SetupReturnToCeiling(self);
    }
}

void EnWallmas_ReturnToCeiling(EnWallmas* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    if (FUN_004ab850(&self->skelAnime) > 20.0f) {
        self->actor.world.pos.y += 20.0f;
        self->timer += 14;
        self->actor.flags &= ~ACTOR_FLAG_HOOKSHOT_ATTACHED;
    }

    if (FUN_004cfac0(&self->skelAnime, 20.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_UP);
    }

    if (self->actor.playerHeightRel < -900.0f) {
        if (WALLMASTER_GET_TYPE(&self->actor) == WALLMASTER_TYPE_FLAG) {
            Actor_Kill(&self->actor);
            return;
        }

        if ((WALLMASTER_GET_TYPE(&self->actor) == WALLMASTER_TYPE_TIMER_ONLY) ||
            (Math_Vec3f_DistXZ(&self->actor.home.pos, &player->actor.world.pos) < self->detectionRadius)) {
            EnWallmas_TimerInit(self, play);
        } else {
            EnWallmas_ProximityOrSwitchInit(self);
        }
    }
}

static void EnWallmas_ThawIfFrozen(EnWallmas* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider.base.colMaterial = COL_MATERIAL_HIT0;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, WALLMASTER_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    }
}

static void EnWallmas_SetupDamage(EnWallmas* self, s32 arg1) {
    FUN_00515538(&self->skelAnime, WALLMASTER_ANIM_DAMAGE, -3.0f);

    if (arg1) {
        func_800BE504(&self->actor, &self->collider);
    }

    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->actor.speed = 5.0f;
    self->actor.velocity.y = 10.0f;
    self->actionFunc = EnWallmas_Damage;
}

void EnWallmas_Stun(EnWallmas* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }

    if (self->timer == 0) {
        EnWallmas_ThawIfFrozen(self, play);
        if (self->actor.colChkInfo.health == 0) {
            EnWallmas_SetupDamage(self, false);
        } else {
            self->actor.world.rot.y = self->actor.shape.rot.y;
            EnWallmas_SetupReturnToCeiling(self);
        }
    }
}

static void EnWallmas_SetupStand(EnWallmas* self) {
    FUN_0050f550(&self->skelAnime, WALLMASTER_ANIM_STAND_UP);
    self->actionFunc = EnWallmas_Stand;
}

void EnWallmas_Land(EnWallmas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        EnWallmas_SetupStand(self);
    }
}

static void EnWallmas_SetupJumpToCeiling(EnWallmas* self) {
    FUN_0050f550(&self->skelAnime, WALLMASTER_ANIM_STOP_WALK);
    self->actionFunc = EnWallmas_JumpToCeiling;
    self->actor.speed = 0.0f;
}

void EnWallmas_Walk(EnWallmas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        EnWallmas_SetupJumpToCeiling(self);
    }

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer + 0x8000, 0xB6);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3) ||
        FUN_004cfac0(&self->skelAnime, 24.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 36.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_WALK);
    }
}

static void EnWallmas_SetupCooldown(EnWallmas* self) {
    FUN_0050f550(&self->skelAnime, WALLMASTER_ANIM_RECOVER_FROM_DAMAGE);
    self->actionFunc = EnWallmas_Cooldown;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
}

static void EnWallmas_SetupDie(EnWallmas* self, PlayState* play) {
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    func_800B3030(play, &self->actor.world.pos, &gZeroVec3f, &gZeroVec3f, 250, -10, 2, 11);
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 11, NA_SE_EN_EXTINCT);
    self->actionFunc = EnWallmas_Die;
}

void EnWallmas_Damage(EnWallmas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health == 0) {
            EnWallmas_SetupDie(self, play);
        } else {
            EnWallmas_SetupCooldown(self);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 13.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
    }

    Math_StepToF(&self->actor.speed, 0.0f, 0.2f);
}

void EnWallmas_WaitForSwitchFlag(EnWallmas* self, PlayState* play) {
    if (Flags_GetSwitch(play, self->switchFlag)) {
        EnWallmas_TimerInit(self, play);
        self->timer = 121;
    }
}

#ifdef NON_MATCHING
// EnWallmas_WaitToDrop and EnWallmas_Drop, with the setups they inline: the game copies yTarget through a core
// register (CopyF32) but addresses it from the self+0x800 base it shares with the VFP reads of yTarget and
// detectionRadius; CopyF32's ldr/str address it as [self, #0x844], so that base's register differs (with a plain
// assignment EnWallmas_Drop is 2 words off: the copy goes through VFP). MM3D's: the timer is 195 (mm 130) and
// plays the aim sound at 120 (mm 80); freezeTimer is compared != 0 and textboxBtnCooldownTimer is a u8;
// EnWallmas_SetupDrop no longer turns to the player or clears ACTOR_FLAG_DRAW_CULLING_DISABLED (EnWallmas_TimerInit
// takes the player's yaw); EnWallmas_SetupLand plays animation 2 from frame 0 (mm 41);
// EnWallmas_SetupTakePlayer morphs to a loop of animation 9, clears unk_28D and sets the timer to -12 (mm -30).
static void EnWallmas_SetupDrop(EnWallmas* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_0046bf8c(&self->skelAnime, WALLMASTER_ANIM_LUNGE, 0.0f, 20.0f,
                 FUN_00240c0c(&self->skelAnime, WALLMASTER_ANIM_LUNGE), ANIMMODE_ONCE, 0.0f);

    CopyF32(&self->yTarget, &player->actor.world.pos.y);
    self->actor.world.pos.y = player->actor.world.pos.y + 300.0f;
    CopyF32(&self->actor.floorHeight, &player->actor.floorHeight);
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnWallmas_Drop;
}

void EnWallmas_WaitToDrop(EnWallmas* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    CopyF32(&self->actor.world.pos.x, &player->actor.world.pos.x);
    CopyF32(&self->actor.world.pos.y, &player->actor.world.pos.y);
    CopyF32(&self->actor.world.pos.z, &player->actor.world.pos.z);
    CopyF32(&self->actor.floorHeight, &player->actor.floorHeight);
    self->actor.floorPoly = player->actor.floorPoly;

    if (self->timer != 0) {
        self->timer--;
    }

    if ((player->stateFlags1 & (PLAYER_STATE1_100000 | PLAYER_STATE1_8000000)) ||
        (player->stateFlags2 & PLAYER_STATE2_80) || (player->textboxBtnCooldownTimer > 0) ||
        (player->actor.freezeTimer != 0) || !(player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
        ((WALLMASTER_GET_TYPE(&self->actor) == WALLMASTER_TYPE_PROXIMITY) &&
         (Math_Vec3f_DistXZ(&self->actor.home.pos, &player->actor.world.pos) > (120.f + self->detectionRadius)))) {
        FUN_001e11e8(NA_SE_EN_FALL_AIM);
        self->timer = 195;
    }

    if (self->timer == 120) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_AIM);
    }

    if (self->timer == 0) {
        EnWallmas_SetupDrop(self, play);
    }
}

static void EnWallmas_SetupLand(EnWallmas* self, PlayState* play) {
    FUN_0046bf8c(&self->skelAnime, WALLMASTER_ANIM_JUMP, 1.0f, 0.0f,
                 FUN_00240c0c(&self->skelAnime, WALLMASTER_ANIM_JUMP), ANIMMODE_ONCE, -3.0f);

    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, 15.0f, 6, 20.0f, 300, 100, true);
    Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_LAND);
    self->actionFunc = EnWallmas_Land;
}

static void EnWallmas_SetupTakePlayer(EnWallmas* self, PlayState* play) {
    Animation_MorphToLoop(&self->skelAnime, WALLMASTER_ANIM_HOVER, -5.0f);
    self->unk_28D = 0;
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->timer = -12;
    self->actionFunc = EnWallmas_TakePlayer;
    CopyF32(&self->yTarget, &self->actor.playerHeightRel);
    Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_18);
}

void EnWallmas_Drop(EnWallmas* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags2 & PLAYER_STATE2_80) || (player->actor.freezeTimer != 0)) {
        EnWallmas_SetupReturnToCeiling(self);
    } else if (!Play_InCsMode(play) && !(player->stateFlags2 & PLAYER_STATE2_10) && (player->invincibilityTimer >= 0) &&
               (self->actor.xzDistToPlayer < 30.0f) && (self->actor.playerHeightRel < -5.0f) &&
               (-(f32)(player->cylinder.dim.height + 10) < self->actor.playerHeightRel)) {
        EnWallmas_SetupTakePlayer(self, play);
    } else if (self->actor.world.pos.y <= self->yTarget) {
        self->actor.world.pos.y = self->yTarget;
        self->actor.velocity.y = 0.0f;
        EnWallmas_SetupLand(self, play);
    }
}
#endif

void EnWallmas_Destroy(Actor* thisx, PlayState* play) {
    EnWallmas* self = (EnWallmas*)thisx;

    Collider_DestroyCylinder(play, &self->collider);

    if (self->actor.parent != NULL) {
        EnEncount1* encount1 = (EnEncount1*)self->actor.parent;

        if ((encount1->actor.update != NULL) && (encount1->spawnActiveCount > 0)) {
            encount1->spawnActiveCount--;
        }
    }
    FUN_001fd148(&self->skelAnime);
    func_0048E654(&self->model);
}

#ifdef NON_MATCHING
// 3 words off, one of them the load armlink puts in place of SkelAnime_GetEndFrame (0x24DD98): the two loads of the
// player's height and the offset are in each other's registers (0x24DD74, 0x24DD7C). With the sum the other way round
// it matches, but nothing shows that. MM3D's: unk_28D, set at the end of the animation, picks the branch (0x24DC80,
// 0x24DDB0).
void EnWallmas_TakePlayer(EnWallmas* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    if (self->unk_28D) {
        CopyF32(&player->actor.world.pos.x, &self->actor.world.pos.x);
        CopyF32(&player->actor.world.pos.z, &self->actor.world.pos.z);

        if (self->timer < 0) {
            self->actor.world.pos.y += 2.0f * 2 / 3;
        } else {
            self->actor.world.pos.y += 10.0f * 2 / 3;
        }

        player->actor.world.pos.y = self->actor.world.pos.y - D_00686DFC[GET_PLAYER_FORM];
        if (self->timer == -12) {
            Player_PlaySfx(player, player->ageProperties->voiceSfxIdOffset + NA_SE_VO_LI_TAKEN_AWAY);
        }

        if (self->timer == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_UP);
        }

        self->timer += 2;
    } else {
        if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3)) {
            Player_PlaySfx(player, player->ageProperties->voiceSfxIdOffset + NA_SE_VO_LI_DAMAGE_S);
            Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_CATCH);
        }

        Math_StepToF(&self->actor.world.pos.y, D_00686DFC[GET_PLAYER_FORM] + player->actor.world.pos.y, 5.0f);

        if (FUN_004cfac0(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3)) {
            self->unk_28D = 1;
        }
    }

    Math_StepToF(&self->actor.world.pos.x, player->actor.world.pos.x, 3.0f);
    Math_StepToF(&self->actor.world.pos.z, player->actor.world.pos.z, 3.0f);

    if (self->timer == 2) {
        Audio_PlaySfx(NA_SE_OC_ABYSS);
        func_80169FDC(play);
    }
}
#endif
}
