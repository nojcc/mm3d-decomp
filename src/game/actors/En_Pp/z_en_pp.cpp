/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pp/z_en_pp.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame count: the
 * ice holds its sound for 90 frames (mm's 60). EnPp_SetupIdle is static because MM3D inlines it.
 * EnPp_SetupCharge is not: MM3D inlines it too, but EnPp_Bounced (z_en_pp_2.cpp) calls its out-of-line copy.
 * EnPp_Jump: mm ends the jump when curFrame (read before SkelAnime_Update) reaches animEndFrame; MM3D asks
 * FUN_0022dc60 (Animation_OnFrame with its 2/3 step) whether animEndFrame is this frame, so curFrame is not read.
 * EnPp_Dead spawns its dust every 5 frames (mm's 3). EnPp_Fragment_Move: the body fragment's type is 13 (mm's 8;
 * MM3D numbers the limbs differently), and mm's `world.pos.y < (waterSurface + 5.0f)` is written
 * `(waterSurface + 5.0f) > world.pos.y`.
 * EnPp_Damaged spawns its dust every 5 frames (mm's 3). EnPp_SetupDead rotates a local MtxF with FUN_00226120
 * (MM3D's Matrix_RotateY on a matrix of the caller's) where mm rotates the matrix stack, and reads it with a static
 * Matrix_MultVecZ of its own; its timer is 23 (mm's 15) and its colour filter 160 for 39 frames (mm's 255 for 25).
 * EnPp_SpawnDust: mm's `accel.z = 0.0f; accel.x = 0.0f;` is `accel.x = accel.z = 0.0f;`. EnPp_ChangeAnim: mm's
 * sAnimations is sEnPpAnimations, data at 0x006815AC holding animation indices, and sAnimationModes is
 * sEnPpAnimationModes (0x006815D4); Animation_GetLastFrame takes the skeleton (FUN_00240c08), and Animation_Change
 * is FUN_0046bf8c. EnPp_Mask_Detach: maskAccelY is mask.accelY, inside bodyPartsPos (z_en_pp.h); func_800B3030
 * takes MM3D's extra argument, 11; the mask's motion is stepped for 30 frames a second (velocity.y by
 * maskAccelY * 2/3, rot.z by 0x2000 * 2 / 3, the position by velocity * 2/3, where mm adds them whole); the flames'
 * y copies floorHeight with CopyF32; falling, it sets the velocity before it advances maskDetachState (mm advances
 * it first).
 * EnPp_CheckCollision: mm's function-local sLedgeCheckAngles is an extern here (z_en_pp.h).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Pp/z_en_pp.h"

extern "C" {

void EnPp_SetupCharge(EnPp* self) {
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

void EnPp_Fragment_Move(EnPp* self, PlayState* play) {
    Vec3f splashPos;
    WaterBox* waterBox;
    f32 waterSurface;
    s32 i;

    SkelAnime_Update(&self->skelAnime);

    // Updates the positions of the blue flames for this fragment. The body fragment has 10 flames, while all other
    // fragments only have a single flame.
    if (EN_PP_GET_TYPE(&self->actor) == EN_PP_TYPE_FRAGMENT_BODY) {
        self->fragmentFlameCount = ARRAY_COUNT(self->fragmentFlamesPos);
        for (i = 0; i < ARRAY_COUNT(self->fragmentFlamesPos); i++) {
            Math_Vec3f_Copy(&self->fragmentFlamesPos[i], &self->fragmentPos);
            self->fragmentFlamesPos[i].x += Math_SinS(0xCCC * i) * 15.0f;
            self->fragmentFlamesPos[i].y += -5.0f;
            self->fragmentFlamesPos[i].z += Math_CosS(0xCCC * i) * 15.0f;
        }
    } else {
        Math_Vec3f_Copy(&self->fragmentFlamesPos[0], &self->fragmentPos);
        self->fragmentFlameCount = 1;
        self->actor.shape.rot.x += self->fragmentAngularVelocity.x;
        self->actor.shape.rot.z += self->fragmentAngularVelocity.z;
    }

    if (BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                         &waterSurface, &waterBox) &&
        ((waterSurface + 5.0f) > self->actor.world.pos.y)) {
        self->timer = 0;
        if (EN_PP_GET_TYPE(&self->actor) == EN_PP_TYPE_FRAGMENT_BODY) {
            for (i = 0; i < 6; i++) {
                Math_Vec3f_Copy(&splashPos, &self->actor.world.pos);
                splashPos.x += Rand_CenteredFloat(10 + (5 * i));
                splashPos.z += Rand_CenteredFloat(40 + (5 * i));
                EffectSsGSplash_Spawn(play, &splashPos, NULL, NULL, 0, (Rand_ZeroOne() * 100.0f) + 400.0f);
            }
        } else {
            EffectSsGSplash_Spawn(play, &self->actor.world.pos, NULL, NULL, 0, 400);
        }

        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 50, NA_SE_EV_BOMB_DROP_WATER);
    }

    if ((self->timer == 0) || (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        Actor_Kill(&self->actor);
    }
}

void EnPp_Damaged(EnPp* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    SkelAnime_Update(&self->skelAnime);
    self->actor.world.rot.y += 0x1000;
    if (self->secondaryTimer == 0) {
        EnPp_SpawnDust(self, play);
        self->secondaryTimer = 5;
    }

    if (self->chargesInStraightLines) {
        Math_ApproachF(&self->actor.world.pos.x, self->targetPos.x, 0.5f, 25.0f);
        Math_ApproachF(&self->actor.world.pos.z, self->targetPos.z, 0.5f, 25.0f);
        self->actor.world.rot.y += 0x1000;
        if ((self->timer == 0) && (EnPp_PointlessPosCheck(self))) {
            EnPp_SetupCharge(self);
        }
    } else if ((self->actor.colorFilterTimer == 0) && (self->damagedVelocity.x < 1.0f) &&
               (self->damagedVelocity.z < 1.0f)) {
        EnPp_SetupCharge(self);
    }

    if (EnPp_CheckCollision(self, play) == EN_PP_COLLISION_RESULT_ABOUT_TO_RUN_OFF_LEDGE) {
        self->damagedVelocity.z = 0.0f;
        self->damagedVelocity.x = 0.0f;
        self->actor.speed = 0.0f;
    }

    if ((fabsf(self->actor.home.pos.y - self->actor.world.pos.y) > 100.0f) &&
        (fabsf(self->actor.floorHeight - player->actor.floorHeight) > 100.0f)) {
        EnPp_SetupDead(self, play);
    }
}

// mm's Matrix_MultVecZ, on a matrix of the caller's.
static inline void Matrix_MultVecZ(MtxF* mtx, f32 z, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][2] * z;
    dest->y = mtx->mf[1][3] + mtx->mf[1][2] * z;
    dest->z = mtx->mf[2][3] + mtx->mf[2][2] * z;
}

void EnPp_SetupDead(EnPp* self, PlayState* play) {
    MtxF mtx;
    Vec3f deadVelocity;
    s32 yawDiff;

    self->secondaryTimer = self->timer = 0;
    if (!self->chargesInStraightLines) {
        FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->actor.yawTowardsPlayer));
        Matrix_MultVecZ(&mtx, -30.0f, &deadVelocity);
        Math_Vec3f_Copy(&self->damagedVelocity, &deadVelocity);
    } else {
        yawDiff = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.home.rot.y));
        self->targetRotY = self->actor.home.rot.y + 0x8000;
        if (yawDiff < 0x3000) {
            self->targetRotY = self->actor.home.rot.y;
        }

        Math_Vec3f_Copy(&self->targetPos, &self->actor.world.pos);
        FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->targetRotY));
        Matrix_MultVecZ(&mtx, -200.0f, &deadVelocity);
        self->targetPos.x += deadVelocity.x;
        self->targetPos.z += deadVelocity.z;
    }

    self->maskBounceAngularVelocity = self->actionVar.isCharging = 0;
    EnPp_ChangeAnim(self, EN_PP_ANIM_DAMAGE);
    self->timer = 23;
    if (((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
         (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) &&
        (self->drawDmgEffTimer == 0)) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    }

    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 39);
    Enemy_StartFinishingBlow(play, &self->actor);
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EN_HIPLOOP_DEAD);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->action = EN_PP_ACTION_DEAD;
    self->actionFunc = EnPp_Dead;
}

static Color_RGBA8 sDustPrimColor = { 60, 50, 20, 255 };

static Color_RGBA8 sDustEnvColor = { 40, 30, 30, 255 };

void EnPp_SpawnDust(EnPp* self, PlayState* play) {
    s32 i;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;

    for (i = 0; i < ARRAY_COUNT(self->backFootPos); i++) {
        velocity.x = Rand_CenteredFloat(2.0f);
        velocity.y = Rand_ZeroFloat(2.0f) + 1.0f;
        velocity.z = Rand_CenteredFloat(2.0f);

        accel.y = -0.1f;
        accel.x = accel.z = 0.0f;

        pos.x = self->backFootPos[i].x + Rand_CenteredFloat(10.0f);
        pos.y = Rand_ZeroFloat(3.0f) + self->actor.floorHeight + 1.0f;
        pos.z = self->backFootPos[i].z + Rand_CenteredFloat(10.0f);

        func_800B0EB0(play, &pos, &velocity, &accel, &sDustPrimColor, &sDustEnvColor, (Rand_ZeroFloat(50.0f) + 60.0f),
                      30, (Rand_ZeroFloat(5.0f) + 20.0f));
    }
}

void EnPp_ChangeAnim(EnPp* self, s32 animIndex) {
    f32 morphFrames = -10.0f;
    f32 playSpeed;
    f32 startFrame;

    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, sEnPpAnimations[self->animIndex]);

    if (self->animIndex >= EN_PP_ANIM_WIND_UP) {
        morphFrames = 0.0f;
    }

    playSpeed = 1.0f;
    if (self->animIndex == EN_PP_ANIM_TURN_TO_FACE_PLAYER) {
        playSpeed = 2.0f;
    }

    startFrame = 0.0f;
    if (self->action == EN_PP_ACTION_BODY_PART_MOVE) {
        startFrame = self->animEndFrame;
    }

    FUN_0046bf8c(&self->skelAnime, sEnPpAnimations[self->animIndex], playSpeed, startFrame, self->animEndFrame,
                 sEnPpAnimationModes[self->animIndex], morphFrames);
}

void EnPp_Mask_Detach(EnPp* self, PlayState* play) {
    if (!CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED) || (self->action == EN_PP_ACTION_MASK_DEAD)) {
        switch (self->actionVar.maskDetachState) {
            case EN_PP_MASK_DETACH_STATE_START:
                self->action = EN_PP_ACTION_MASK_DEAD;
                self->mask.accelY = 50.0f;
                self->maskVelocity.y = -230.0f;
                self->maskVelocity.x = -150.0f;
                Actor_PlaySfx(&self->actor, NA_SE_EN_HIPLOOP_MASC_OFF);
                self->actionVar.maskDetachState = EN_PP_MASK_DETACH_STATE_FALL;
                break;

            case EN_PP_MASK_DETACH_STATE_FALL:
                if (self->maskPos.y > 800.0f) {
                    self->mask.accelY = 50.0f;
                    self->maskVelocity.y = -200.0f;
                    self->maskVelocity.x = -150.0f;
                    self->actionVar.maskDetachState++;
                }
                break;

            case EN_PP_MASK_DETACH_STATE_DIE:
                if (self->maskPos.y > 900.0f) {
                    if (self->maskVelocity.y > 0.0f) {
                        Vec3f maskFirePos;
                        Vec3f sMaskFireVelocityAndAccel[] = {
                            { 1.0f, 0.0f, 0.5f },   { 1.0f, 0.0f, -0.5f },  { -1.0f, 0.0f, 0.5f },
                            { -1.0f, 0.0f, -0.5f }, { 0.5f, 0.0f, 1.0f },   { -0.5f, 0.0f, 1.0f },
                            { 0.5f, 0.0f, -1.0f },  { -0.5f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f },
                        };
                        s32 i;

                        for (i = 0; i < ARRAY_COUNT(sMaskFireVelocityAndAccel); i++) {
                            Math_Vec3f_Copy(&maskFirePos, &self->maskFlamesBasePos);
                            maskFirePos.x += Rand_CenteredFloat(20.0f);
                            CopyF32(&maskFirePos.y, &self->actor.floorHeight);
                            maskFirePos.z += Rand_CenteredFloat(20.0f);
                            func_800B3030(play, &maskFirePos, &sMaskFireVelocityAndAccel[i],
                                          &sMaskFireVelocityAndAccel[i], 70, 0, 2, 11);
                        }

                        Actor_Kill(&self->actor);
                    }
                }
                break;
        }

        self->maskVelocity.y += self->mask.accelY * (2.0f / 3);
        self->maskRot.z += 0x2000 * 2 / 3;
        self->maskPos.x += self->maskVelocity.x * (2.0f / 3);
        self->maskPos.y += self->maskVelocity.y * (2.0f / 3);
        self->maskPos.z += self->maskVelocity.z * (2.0f / 3);
    }
}

s32 EnPp_CheckCollision(EnPp* self, PlayState* play) {
    s16 angle;
    s32 i;

    angle = self->actor.world.rot.y;
    if (self->action == EN_PP_ACTION_DAMAGED) {
        angle = self->targetRotY;
    }

    Math_Vec3f_Copy(&self->wallCheckPos, &self->actor.world.pos);
    for (i = 0; i < ARRAY_COUNT(self->ledgeCheckPos); i++) {
        Math_Vec3f_Copy(&self->ledgeCheckPos[i], &self->actor.world.pos);
        self->ledgeCheckPos[i].x += Math_SinS(sLedgeCheckAngles[i] + angle) * 70.0f;
        self->ledgeCheckPos[i].y = self->actor.floorHeight - 10.0f;
        self->ledgeCheckPos[i].z += Math_CosS(sLedgeCheckAngles[i] + angle) * 70.0f;
        if (!BgCheck_SphVsFirstPoly(&play->colCtx, &self->ledgeCheckPos[i], 20.0f)) {
            return EN_PP_COLLISION_RESULT_ABOUT_TO_RUN_OFF_LEDGE;
        }
    }

    self->wallCheckPos.x += Math_SinS(angle) * 40.0f;
    self->wallCheckPos.y = self->actor.world.pos.y + 20.0f;
    if (self->chargesInStraightLines) {
        self->wallCheckPos.y += 20.0f;
    }

    self->wallCheckPos.z += Math_CosS(angle) * 40.0f;
    if (BgCheck_SphVsFirstWall(&play->colCtx, &self->wallCheckPos, 10.0f)) {
        return EN_PP_COLLISION_RESULT_ABOUT_TO_RUN_INTO_WALL;
    }

    return EN_PP_COLLISION_RESULT_OK;
}
}
