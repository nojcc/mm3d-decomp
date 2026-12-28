/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's idleTimer of 23 where mm's is 15. EnBigpo_SetupFireRevealed, EnBigpo_UpdateSpin,
 * EnBigpo_SetupSpinDown, EnBigpo_SetupWarpOut (idleTimer 48 where mm's is 32, speed cleared first) and
 * EnBigpo_SetupDeath, EnBigpo_InitHiddenFire, EnBigpo_SetupRevealedFireIdle (idleTimer 15000 where mm's is 10000) and
 * EnBigpo_SetupSpawnCutscene, EnBigpo_SetupWarpIn (angularVelocity 0x1555 where mm's is 0x2000, the animation as an
 * index (FUN_00512ba4), and the distance times the sine and cosine where mm multiplies them by the distance) and
 * EnBigpo_ChangeToFireCounting are static here because MM3D inlines them; SkelAnime_Update is MM3D's inline copy. The
 * hidden and revealed fire functions keep mm's order: their action functions refer to each other in a cycle, and in
 * another order armcc calls EnBigpo_SetupFireRevealed from EnBigpo_WaitingForDampe instead of inlining it.
 * EnBigpo_DrawCircleFlames (NON_MATCHING) has no matrix stack: it turns and scales actor.modelMtx in place (an inlined
 * Matrix_Scale, as func_808F96E4's in z_en_horse_game_check.cpp) and draws a model per fire at the fire's position,
 * where mm builds display lists; Lights_PointNoGlowSetInfo takes MM3D's extra 8.
 * EnBigpo_SelectRandomFireLocations clears the chosen fire's ATTENTION_ENABLED flag before it sets its unk20C (mm's
 * sets unk20C first). EnBigpo_IdleFlying's hover cycle wraps at 60 with a sine step of M_PIf / 30 (mm's 40 and / 20),
 * and its random turn is scaled to 30 fps with STEP_30FPS (the macro calls Rand_Next and Rand_ZeroOne twice, as the
 * game does); its inlined EnBigpo_SetupSpinUp sets only angularVelocity, speed (before actionFunc, mm's after) and
 * actionFunc: MM3D's does not change the collider.
 * EnBigpo_SpawnCutsceneStage2, EnBigpo_SpawnCutsceneStage6 and EnBigpo_WarpingOut, with
 * EnBigpo_RotateSpawnCutsceneFires, EnBigpo_LowerCutsceneSubCamera, EnBigpo_SpawnCutsceneStage3 and
 * EnBigpo_SpawnCutsceneStage7 static (MM3D inlines them): the fires' offsets multiply the radius by the sine and
 * cosine (mm the sine and cosine by the radius); stage 3 sets fireRadius and velocity.y before angularVelocity and
 * actionFunc and plays EN_BIGPO_SFX_FIRES_GATHER at the Big Poe (mm plays none); stage 6 reads the alpha before it
 * turns the Big Poe, steps it by 7 with thresholds 60, 120 and 255 (mm's 10, 90, 180 and 255), lowers velocity.y by
 * 0.25f * 2 / 3 before angularVelocity by 0x55 (mm's 0x80, after), and draws with drawColor (0x880); stage 7's
 * idleTimer is 23 (mm's 15) and it starts the mini-boss music with FUN_0043f6b4, which takes play;
 * EnBigpo_WarpingOut slows the spin below 24 (mm's 16) and fades by 255 / 48 a frame (mm's 255 / 32).
 * EnBigpo_ScoopSoulAppearing (0x37FF38) rises by 2.0f * 2.0f / 3.0f a frame (mm's 2) and fades in by STEP_30FPS(20)
 * (mm's 20); its inlined EnBigpo_SetupScoopSoulIdle sets idleTimer 600 (mm's 400). EnBigpo_AdjustDrawAlpha is mm's
 * EnBigpo_AdjustPoAlpha on MM3D's drawColor (0x880); it has another name here because EnBigpo_AdjustPoAlpha is at
 * present the name of 0x2AF040, a function only the Poe (actor 0x183, En_Poh) reaches.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

static void EnBigpo_SetupFireRevealed(EnBigpo* self);
static void EnBigpo_SetupRevealedFireIdle(EnBigpo* self);
static void EnBigpo_SetupScoopSoulIdle(EnBigpo* self);

static void EnBigpo_AdjustDrawAlpha(EnBigpo* self, s32 alphaDiff) {
    s32 newAlpha = self->drawColor.a + alphaDiff;
    f32 lowerAlpha;
    f32 newXYScale;

    self->drawColor.a = (newAlpha < 0) ? 0 : ((newAlpha > 255) ? 255 : newAlpha);

    lowerAlpha = self->drawColor.a * (1.0f / 255.0f);
    if (alphaDiff < 0) {
        newXYScale = (0.0056000003f * lowerAlpha) + 0.0014000001f;
        self->actor.scale.x = newXYScale;
        self->actor.scale.z = newXYScale;
        self->actor.scale.y = (0.007f - (0.007f * lowerAlpha)) + 0.007f;
    } else {
        Actor_SetScale(&self->actor, lowerAlpha * 0.007f);
        self->actor.world.pos.y = self->savedHeight + (lowerAlpha * 15.0f);
        lowerAlpha = 1.0f;
    }

    self->drawColor.r = 255.0f * lowerAlpha;
    self->drawColor.g = 200.0f * lowerAlpha;
    self->drawColor.b = 0;
}

void EnBigpo_ScoopSoulAppearing(EnBigpo* self, PlayState* play) {
    self->savedHeight += 2.0f * 2.0f / 3.0f;
    EnBigpo_AdjustDrawAlpha(self, STEP_30FPS(20)); // increase visibility
    if (self->drawColor.a == 255) {                // fully visible
        EnBigpo_SetupScoopSoulIdle(self);
    }
}

static void EnBigpo_SetupScoopSoulIdle(EnBigpo* self) {
    self->savedHeight = self->actor.world.pos.y;
    Actor_SetFocus(&self->actor, -10.0f);
    self->idleTimer = 600;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnBigpo_ScoopSoulIdle;
}

void FUN_00380010(EnBigpo* self, PlayState* play) {
    EnBigpo_AdjustPoAlpha(self, -13);
    if (self->mainColor.a == 0) { // fully invisible
        Actor_Kill(&self->actor);
    }
}

static void EnBigpo_UpdateSpin(EnBigpo* self) {
    s16 oldYaw = self->actor.shape.rot.y;

    self->actor.shape.rot.y += self->angularVelocity;
    if ((oldYaw < 0) && (self->actor.shape.rot.y > 0)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_ROLL); // spinning sfx during spin attack
    }
}

static void EnBigpo_SetupSpinDown(EnBigpo* self) {
    self->collider.base.atFlags &= ~AT_ON;
    self->actionFunc = EnBigpo_SpinningDown;
}

static void EnBigpo_SetupSpinAttack(EnBigpo* self) {
    // set flying direction at player (not spinning direction)
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actionFunc = EnBigpo_SpinAttack;
}

// MM3D spins up by 0x155 a frame (mm's 0x200 at 20 fps) and makes the collider metal once the spin passes 0xD55,
// which mm does in EnBigpo_SetupSpinUp.
void EnBigpo_SpinningUp(EnBigpo* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->angularVelocity += 0x155;
    EnBigpo_UpdateSpin(self);
    if (self->angularVelocity >= 0xD55) {
        self->collider.base.colMaterial = COL_MATERIAL_METAL;
        self->collider.base.acFlags |= AC_HARD;
        self->collider.base.atFlags |= AT_ON;
    }
    if (self->angularVelocity >= 0x2800) {
        EnBigpo_SetupSpinAttack(self);
    }
}

void EnBigpo_SpinAttack(EnBigpo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.speed, 10.0f, 1.0f);
    Math_SmoothStepToF(&self->actor.world.pos.y, player->actor.world.pos.y, 0.3f, 7.5f, 1.0f);
    EnBigpo_UpdateSpin(self);
    yawDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    // because acFlags AC_HARD and COL_MATERIAL_METAL, if we hit it means we contacted as attack
    if ((self->collider.base.atFlags & AT_HIT) ||
        ((ABS_ALT(yawDiff) > 0x4000) && (self->actor.xzDistToPlayer > 50.0f))) {
        // hit the player OR the poe has missed and flew past player
        EnBigpo_SetupSpinDown(self);
    }
}

void EnBigpo_SpinningDown(EnBigpo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToF(&self->actor.world.pos.y, player->actor.world.pos.y + 100.0f, 0.3f, 5.0f, 1.0f);
    Math_StepToF(&self->actor.speed, 0.0f, 0.2f);
    if (Math_ScaledStepToS(&self->angularVelocity, 0, 0x200)) {
        // spin down complete, re-allow hittable
        self->collider.base.colMaterial = COL_MATERIAL_HIT3;
        self->collider.base.acFlags &= ~AC_HARD;
        self->collider.elem.acDmgInfo.dmgFlags |= 0x8000;
        EnBigpo_SetupIdleFlying(self);
    }
    EnBigpo_UpdateSpin(self);
}

static void EnBigpo_SetupWarpOut(EnBigpo* self) {
    self->actor.speed = 0.0f;
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->angularVelocity = 0x2000;
    self->idleTimer = 48;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PO_DISAPPEAR);
    self->actionFunc = EnBigpo_WarpingOut;
}

static void EnBigpo_SetupDeath(EnBigpo* self) {
    self->idleTimer = 0;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->actionFunc = EnBigpo_BurnAwayDeath;
}

void EnBigpo_CheckHealth(EnBigpo* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health == 0) {
            EnBigpo_SetupDeath(self);
        } else {
            EnBigpo_SetupWarpOut(self);
        }
    }
}

static void EnBigpo_SetupSpawnCutscene(EnBigpo* self) {
    CutsceneManager_Queue(self->actor.csId, 1);
    self->actionFunc = EnBigpo_WaitCutsceneQueue;
}

void EnBigpo_FireCounting(EnBigpo* self, PlayState* play) {
    EnBigpo* firePo;
    s32 activatedFireCount = 0;

    for (firePo = (EnBigpo*)self->actor.child; firePo; firePo = (EnBigpo*)firePo->actor.child) {
        if ((firePo->actor.params == BIG_POE_TYPE_REVEALED_FIRE) && (firePo->actionFunc == EnBigpo_RevealedFireIdle)) {
            activatedFireCount++;
        }
    }

    if (activatedFireCount == 3) { // all fires found
        EnBigpo_SetupSpawnCutscene(self);
    }
}

static void EnBigpo_InitHiddenFire(EnBigpo* self) {
    self->actor.draw = NULL;
    self->actionFunc = EnBigpo_WaitingForDampe;
}

void EnBigpo_WaitingForDampe(EnBigpo* self, PlayState* play) {
    if (self->actor.params == BIG_POE_TYPE_REVEALED_FIRE) {
        EnBigpo_SetupFireRevealed(self);
    }
}

static void EnBigpo_SetupFireRevealed(EnBigpo* self) {
    self->actor.draw = EnBigpo_RevealedFire;
    self->idleTimer = 23;
    self->actionFunc = EnBigpo_RevealedFireGrowing;
}

void EnBigpo_RevealedFireGrowing(EnBigpo* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.x, 0.01f, 0.0005f)) {
        self->idleTimer--;
        if (self->idleTimer == 0) {
            EnBigpo_SetupRevealedFireIdle(self);
        }
    }
    self->actor.scale.z = self->actor.scale.x;
    self->actor.scale.y = ((0.01f - self->actor.scale.x) * 0.5f) + 0.01f;
}

static void EnBigpo_SetupRevealedFireIdle(EnBigpo* self) {
    self->idleTimer = 15000; // 8 minutes until the fire leaves, mm's 10000 at 30 frames a second
    self->actionFunc = EnBigpo_RevealedFireIdle;
}

void EnBigpo_RevealedFireIdle(EnBigpo* self, PlayState* play) {
    if (self->idleTimer > 0) {
        if (self->idleTimer == 0) {
            //! @bug: unreachable code
            self->actor.params = BIG_POE_TYPE_UNK5;
        }
    } else {
        if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.001f)) {
            self->actor.params = BIG_POE_TYPE_CHOSEN_FIRE;
            EnBigpo_InitHiddenFire(self);
        }
        self->actor.scale.z = self->actor.scale.x;
        self->actor.scale.y = ((0.01f - self->actor.scale.x) * 0.5f) + 0.01f;
    }
}
static void EnBigpo_SetupScoopSoulLeaving(EnBigpo* self) {
    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED);
    self->actionFunc = EnBigpo_ScoopSoulFadingAway;
}

void EnBigpo_ScoopSoulIdle(EnBigpo* self, PlayState* play) {
    DECR(self->idleTimer);
    if (Actor_HasParent(&self->actor, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->idleTimer == 0) {
        // took too long, soul is leaving
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_LAUGH);
        EnBigpo_SetupScoopSoulLeaving(self);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MAX, 35.0f, 60.0f);
        self->actor.world.pos.y = (Math_SinF(self->idleTimer * (M_PIf / 30)) * 5.0f) + self->savedHeight;
    }
}

static void EnBigpo_SetupWarpIn(EnBigpo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distance = CLAMP_MIN(self->actor.xzDistToPlayer, 200.0f);
    s16 randomYaw = ((s32)Rand_Next() >> 0x14) + self->actor.yawTowardsPlayer;

    Actor_PlaySfx(&self->actor, NA_SE_EN_STALKIDS_APPEAR);
    FUN_00512ba4(&self->skelAnime, EN_BIGPO_ANIM_AWAKEN_STRETCH);
    self->angularVelocity = 0x1555;
    self->actor.world.pos.x = (distance * Math_SinS(randomYaw)) + player->actor.world.pos.x;
    self->actor.world.pos.z = (distance * Math_CosS(randomYaw)) + player->actor.world.pos.z;
    self->actionFunc = EnBigpo_WarpingIn;
}

static void EnBigpo_ChangeToFireCounting(EnBigpo* self) {
    self->actionFunc = EnBigpo_FireCounting;
}

void EnBigpo_SelectRandomFireLocations(EnBigpo* self, PlayState* play) {
    Actor* enemyPtr;
    EnBigpo* randomFirePo;
    s32 fireIndex;
    s32 randomIndex;
    s32 fireCount = 0;

    for (enemyPtr = GET_FIRST_ENEMY(play); enemyPtr != NULL; enemyPtr = enemyPtr->next) {
        if ((enemyPtr->id == ACTOR_EN_BIGPO) && (enemyPtr->params == BIG_POE_TYPE_POSSIBLE_FIRE)) {
            fireCount++;
        }
    }

    if (fireCount < ARRAY_COUNT(self->fires)) {
        self->actor.draw = EnBigpo_DrawMainBigpo;
        Actor_SetScale(&self->actor, 0.014f);
        EnBigpo_SetupWarpIn(self, play);
        Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
        self->actor.world.pos.y += 100.0f;
        return;
    }

    for (fireIndex = 0; fireIndex < ARRAY_COUNT(self->fires); fireIndex++, fireCount--) {
        enemyPtr = GET_FIRST_ENEMY(play);
        randomIndex = ((s32)Rand_ZeroFloat(fireCount)) % fireCount;

        while (enemyPtr != NULL) {
            if ((enemyPtr->id == ACTOR_EN_BIGPO) && (enemyPtr->params == BIG_POE_TYPE_POSSIBLE_FIRE)) {
                if (randomIndex == 0) {
                    randomFirePo = (EnBigpo*)enemyPtr;
                    randomFirePo->actor.params = BIG_POE_TYPE_CHOSEN_FIRE;
                    Math_Vec3f_Copy(&self->fires[fireIndex].pos, &randomFirePo->actor.world.pos);
                    randomFirePo->actor.parent = (Actor*)self;
                    randomFirePo->actor.update = EnBigpo_UpdateFire;
                    Actor_ChangeCategory(play, &play->actorCtx, &randomFirePo->actor, ACTORCAT_PROP);
                    randomFirePo->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
                    randomFirePo->unk20C = fireIndex;
                    Actor_SetScale(&randomFirePo->actor, 0);

                    if (self->actor.child == NULL) {
                        self->actor.child = &randomFirePo->actor;
                    } else {
                        randomFirePo->actor.child = self->actor.child;
                        self->actor.child = &randomFirePo->actor;
                    }
                    break;
                }

                randomIndex--;
            }
            enemyPtr = enemyPtr->next;
        }
    }

    for (enemyPtr = GET_FIRST_ENEMY(play); enemyPtr != NULL; enemyPtr = enemyPtr->next) {
        if ((enemyPtr->id == ACTOR_EN_BIGPO) && (enemyPtr->params == BIG_POE_TYPE_POSSIBLE_FIRE)) {
            randomFirePo = (EnBigpo*)enemyPtr;
            randomFirePo->actionFunc = EnBigpo_Die;
            randomFirePo->actor.update = EnBigpo_UpdateFire;
        }
    }

    EnBigpo_ChangeToFireCounting(self);
}

static void EnBigpo_SetupSpinUp(EnBigpo* self) {
    self->angularVelocity = 0x800;
    self->actor.speed = 0.0f;
    self->actionFunc = EnBigpo_SpinningUp;
}

void EnBigpo_IdleFlying(EnBigpo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    DECR(self->idleTimer);

    // flight position calculations
    self->hoverHeightCycleTimer = (self->hoverHeightCycleTimer == 0) ? 60 : (self->hoverHeightCycleTimer - 1);
    Math_StepToF(&self->savedHeight, player->actor.world.pos.y + 100.0f, 1.5f);
    self->actor.world.pos.y = (Math_SinF(self->hoverHeightCycleTimer * (M_PIf / 30)) * 10.0f) + self->savedHeight;
    Math_StepToF(&self->actor.speed, 3.0f, 0.2f);
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_FLY);
    if (FUN_00503b04(&self->actor, &self->actor.home.pos) > 300.0f) {
        self->unk208 = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    }

    if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->unk208, 0x200) && (Rand_ZeroOne() < 0.075f)) {
        self->unk208 += (s16)STEP_30FPS((s32)(((Rand_Next() >> 0x14) + 0x1000) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1)));
    }
    self->actor.world.rot.y = self->actor.shape.rot.y;

    if (self->idleTimer == 0) {
        // poe's break is done, time to attack
        EnBigpo_SetupSpinUp(self);
    }
}

static void EnBigpo_RotateSpawnCutsceneFires(EnBigpo* self) {
    EnBigpoFireEffect* firePtr;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->fires); i++) {
        firePtr = &self->fires[i];
        firePtr->pos.x = (self->fireRadius * Math_SinS(self->actor.shape.rot.y)) + self->actor.world.pos.x;
        firePtr->pos.z = (self->fireRadius * Math_CosS(self->actor.shape.rot.y)) + self->actor.world.pos.z;
        self->actor.shape.rot.y += 0x5555;
    }
}

/*
 * Lowers the position/eye of the camera during the Big Poe spawn cutscene
 */
static void EnBigpo_LowerCutsceneSubCamera(EnBigpo* self, PlayState* play) {
    Camera* subCam;

    if (self->subCamId != SUB_CAM_ID_DONE) {
        subCam = Play_GetCamera(play, self->subCamId);
        subCam->eye.y -= self->actor.velocity.y;
        if (self->actor.velocity.y > 0.0f) {
            subCam->eye.x -= 1.5f * Math_SinS(self->actor.yawTowardsPlayer);
            subCam->eye.z -= 1.5f * Math_CosS(self->actor.yawTowardsPlayer);
        }
        Play_SetCameraAtEye(play, self->subCamId, &self->actor.focus.pos, &subCam->eye);
    }
}

/*
 * stage 3: switch to fires rotating
 */
static void EnBigpo_SpawnCutsceneStage3(EnBigpo* self) {
    self->fireRadius = 200.0f;
    self->actor.velocity.y = 0.0f;
    self->angularVelocity = 0x1000;
    self->actionFunc = EnBigpo_SpawnCutsceneStage4;
    Audio_PlaySfx_AtPos(&self->actor.world.pos, EN_BIGPO_SFX_FIRES_GATHER);
}

/*
 * stage 2: fires are growing to full size
 */
void EnBigpo_SpawnCutsceneStage2(EnBigpo* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.x, 0.01f, 0.001f)) {
        EnBigpo_SpawnCutsceneStage3(self);
    }
    self->actor.scale.z = self->actor.scale.x;
    self->actor.scale.y = ((0.01f - self->actor.scale.x) * 0.5f) + 0.01f;
}

/*
 * stage 7:  big poe now fully visible
 */
static void EnBigpo_SpawnCutsceneStage7(EnBigpo* self, PlayState* play) {
    self->idleTimer = 23;
    if (self->storePrevBgm == false) {
        FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
        self->storePrevBgm = true;
    }
    self->actionFunc = EnBigpo_SpawnCutsceneStage8;
}

/*
 * stage 6:  big poe becoming more visible in the flames
 *           and flames dissapearing
 */
void EnBigpo_SpawnCutsceneStage6(EnBigpo* self, PlayState* play) {
    s32 i;
    s32 alphaPlus; // color alpha + 7

    FUN_004cfab0(&self->skelAnime);
    alphaPlus = self->drawColor.a + 7; // decrease transparency
    self->actor.shape.rot.y += self->angularVelocity;
    EnBigpo_RotateSpawnCutsceneFires(self);
    if (alphaPlus >= 60) {
        self->actor.velocity.y -= 0.25f * 2.0f / 3.0f;
        self->angularVelocity -= 0x55;
        if (alphaPlus >= 120) {
            Math_ScaledStepToS(&self->actor.world.rot.y, 0, 0x180);
        }
    }
    self->actor.world.pos.y += self->actor.velocity.y;

    for (i = 0; i < ARRAY_COUNT(self->fires); i++) {
        self->fires[i].pos.y += self->actor.velocity.y;
    }

    EnBigpo_LowerCutsceneSubCamera(self, play);
    if (alphaPlus >= 255) {
        self->drawColor.a = 255; // fully visible
        EnBigpo_SpawnCutsceneStage7(self, play);
    } else {
        self->drawColor.a = alphaPlus;
    }
}

void EnBigpo_WarpingOut(EnBigpo* self, PlayState* play) {
    DECR(self->idleTimer);
    self->actor.shape.rot.y += self->angularVelocity;
    if (self->idleTimer < 24) {
        Math_ScaledStepToS(&self->angularVelocity, 0, 0x200);
    }
    self->drawColor.a = self->idleTimer * (255.0f / 48.0f);
    if (self->idleTimer == 0) {
        self->drawColor.a = 0; // fully invisible
        EnBigpo_SetupWarpIn(self, play);
    }
}

#ifdef NON_MATCHING
// 21 words off, one word long: the game copies each fire's position into modelMtx's translation through core
// registers at their own offsets from `this`; CopyF32 makes a this+0x100 base for the three, which takes a register.
void EnBigpo_DrawCircleFlames(Actor* thisx, PlayState* play) {
    EnBigpo* self = (EnBigpo*)thisx;
    s16 fireRadius;
    s32 i;

    FUN_00226120(&thisx->modelMtx, MTXMODE_NEW,
                 BINANG_TO_RAD(BINANG_ROT180(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)))));
    if (self->actionFunc == EnBigpo_SpawnCutsceneStage6) {
        Mtx_Scale(&thisx->modelMtx, 0.01f, 0.01f, 0.01f);
        fireRadius = 500;
    } else {
        Mtx_Scale(&thisx->modelMtx, thisx->scale.x, thisx->scale.y, thisx->scale.z);
        fireRadius = TRUNCF_BINANG(thisx->scale.x * 500.0f * 100.0f);
    }

    for (i = 0; i < ARRAY_COUNT(self->fires); i++) {
        EnBigpoFireEffect* firePtr = &self->fires[i];

        Lights_PointNoGlowSetInfo(&firePtr->info, firePtr->pos.x, firePtr->pos.y, firePtr->pos.z, 170, 255, 255,
                                  fireRadius, 8);
        CopyF32(&thisx->modelMtx.mf[0][3], &firePtr->pos.x);
        CopyF32(&thisx->modelMtx.mf[1][3], &firePtr->pos.y);
        CopyF32(&thisx->modelMtx.mf[2][3], &firePtr->pos.z);
        FUN_001fe898(*self->fireModels[i], &thisx->modelMtx);
        FUN_0020a898(*self->fireModels[i], 0);
    }
}
#endif
}
