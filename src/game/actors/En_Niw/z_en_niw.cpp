/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Niw/z_en_niw.c. Function bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's:
 * - EnNiw_Trigger: the storm timer of 15 where mm's is 10.
 * - EnNiw_SetupIdle and EnNiw_SetupRunAway: the animations are indices (NIW_SKELANIM_IDLE 1 and NIW_SKELANIM_RUN_AWAY
 *   2, where mm passes gNiwIdleAnim to both), Animation_GetLastFrame takes the skeleton (FUN_00240c08) and
 *   Animation_Change is FUN_0046bf8c; EnNiw_SetupIdle morphs over -3.0f (mm's -10.0f). EnNiw_SetupRunAway sets speed
 *   before niwState and actionFunc (mm sets it last). EnNiw_SetupRunAway is static (MM3D inlines it);
 *   EnNiw_SetupIdle is inlined into EnNiw_LandBeforeIdle and called out of line elsewhere.
 * - EnNiw_UpdateRunning: the timers are x1.5 for 30 fps: hopTimer 5 (mm's 3), runningDirectionTimer 8 (5),
 *   runAwayTimer 225 (150), yawTimer 105 (70); the running angles are sEnNiwRunningAngles (mm's sRunningAngles).
 * - EnNiw_Thrown: hoppingTimer 120 (mm's 80), runAwayTimer 150 (100), sfxTimer1 and heldTimer 45 (30), and it offers
 *   to be carried while hoppingTimer > 8 (mm's 5). On landing it sets velocity.y before sfxTimer1 (mm: after), and
 *   when picked up it zeroes speed after unk2EC (mm: last).
 * - EnNiw_AnimateWingHead (NON_MATCHING): the timers are x1.5 (5, 3, 8; the random one Rand_ZeroFloat(30.0f) times
 *   3.0f / 2.0f, rounded) and it ends after the switch; mm's tempOne is dropped.
 * - EnNiw_Init (NON_MATCHING): MM3D sets the skeleton up in place (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and
 *   FUN_004c3b88, with skeleton and animation 0), makes a model for each of the twenty feathers and sets bit 3 of the
 *   byte at actor+0x20; sfxTimer1 and heldTimer are 45 (30), and D_808934C4 is a local.
 * EnNiw_Swimming is in z_en_niw_2.cpp. */
#include "game/actors/En_Niw/z_en_niw.h"

extern "C" {

void EnNiw_Trigger(EnNiw* self, PlayState* play) {
    self->cuccoStormTimer = 15;
    self->nextAnimIndex = NIW_ANIM_HEAD_PECKING;
    self->niwState = NIW_STATE_ANGRY1;
    self->actionFunc = EnNiw_Upset;
}

#ifdef NON_MATCHING
// EnNiw_SpawnAttackNiw: 6 words off, registers only: MM3D keeps yView in s19 and zView in s18, where this has them the
// other way round (mm's x, y, z order is 13 off). MM3D's products put the view delta first, and its timer is 15.
void EnNiw_SpawnAttackNiw(EnNiw* self, PlayState* play) {
    f32 xView;
    f32 yView;
    f32 zView;
    Vec3f newNiwPos;
    Actor* attackNiw;

    if ((self->attackNiwSpawnTimer == 0) && (self->attackNiwCount < 7)) {
        yView = play->view.at.y - play->view.eye.y;
        xView = play->view.at.x - play->view.eye.x;
        zView = play->view.at.z - play->view.eye.z;
        newNiwPos.x = play->view.eye.x + (xView * (Rand_ZeroOne() - 0.5f));
        newNiwPos.y = play->view.eye.y + 50.0f + (yView * 0.5f) + Rand_CenteredFloat(0.3f);
        newNiwPos.z = play->view.eye.z + (zView * (Rand_ZeroOne() - 0.5f));
        attackNiw = Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_ATTACK_NIW, newNiwPos.x,
                                       newNiwPos.y, newNiwPos.z, 0, 0, 0, ATTACK_NIW_REGULAR);

        if (attackNiw != NULL) {
            self->attackNiwCount++;
            self->attackNiwSpawnTimer = 15;
        }
    }
}
#endif

void EnNiw_SetupIdle(EnNiw* self) {
    FUN_0046bf8c(&self->skelAnime, NIW_SKELANIM_IDLE, 1.0f, 0.0f, FUN_00240c08(&self->skelAnime, NIW_SKELANIM_IDLE),
                 ANIMMODE_LOOP, -3.0f);
    self->niwState = NIW_STATE_IDLE;
    self->actionFunc = EnNiw_Idle;
}

#ifdef NON_MATCHING
// 9 words off, registers only: the game has play in r7 and the zero in r8, this the other way round.
void EnNiw_Init(Actor* thisx, PlayState* play) {
    EnNiw* self = (EnNiw*)thisx;
    Vec3f D_808934C4;
    ZARInfo* zarInfo;
    s32 i;

    D_808934C4.z = D_808934C4.y = D_808934C4.x = 90000.0f;

    if (self->actor.params < 0) { // all scene spawned cucco are (-1)
        self->actor.params = NIW_TYPE_REGULAR;
    }

    Math_Vec3f_Copy(&self->unk2BC, &D_808934C4);

    self->niwType = self->actor.params;
    Actor_ProcessInitChain(&self->actor, sEnNiwInitChain);

    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 25.0f);

    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)0, self->jointTable, self->morphTable, NIW_LIMB_MAX);
    for (i = 0; i < ARRAY_COUNT(self->featherModels); i++) {
        self->featherModels[i] = func_003B9C2C(&self->actor, play, 1, 1);
    }
    self->unk_6D4 = -1;
    thisx->unk_020[0] |= 8;
    Math_Vec3f_Copy(&self->unk2A4, &self->actor.world.pos);
    Math_Vec3f_Copy(&self->unk2B0, &self->actor.world.pos);

    self->unk308 = 10.0f;
    Actor_SetScale(&self->actor, 0.01f);

    if (self->niwType == NIW_TYPE_UNK1) {
        Actor_SetScale(&self->actor, (BREG(86) / 10000.0f) + 0.004f);
    }

    // random health between 10-20
    // health at zero triggers cucco storm not death
    self->actor.colChkInfo.health = Rand_ZeroFloat(9.99f) + 10.0f;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;

    if (self->niwType == NIW_TYPE_REGULAR) {
        Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnNiwCylinderInit);
    }

    if (self->niwType == NIW_TYPE_HELD) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_CHICKEN_CRY_M);
        self->sfxTimer1 = 45;
        self->actor.speed = 0.0f;
        self->heldTimer = 45;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->unk2BC.z = 0.0f;
        self->actor.velocity.y = 0.0f;
        self->actor.gravity = 0.0f;
        self->niwState = NIW_STATE_HELD;
        self->actionFunc = EnNiw_Held;
    } else {
        EnNiw_SetupIdle(self);
    }
}
#endif

static void EnNiw_SetupRunAway(EnNiw* self) {
    FUN_0046bf8c(&self->skelAnime, NIW_SKELANIM_RUN_AWAY, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, NIW_SKELANIM_RUN_AWAY), ANIMMODE_LOOP, -10.0f);
    self->isRunningRight = Rand_ZeroFloat(1.99f);
    self->actor.speed = 4.0f;
    self->niwState = NIW_STATE_RUNNING;
    self->actionFunc = EnNiw_RunAway;
}

void EnNiw_UpdateRunning(EnNiw* self, PlayState* play, s32 isStormCucco) {
    f32 runningDirection;
    f32 targetRotY;
    f32* runningAngles = sEnNiwRunningAngles;

    if (self->hopTimer == 0) {
        self->hopTimer = 5;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.velocity.y = 3.5f; // hopping up while running away
        }
    }

    if (self->runningDirectionTimer == 0) {
        self->isRunningRight++;
        self->isRunningRight &= 1;
        self->runningDirectionTimer = 8;
    }

    if (!self->isRunningRight) {
        runningDirection = runningAngles[isStormCucco];
    } else {
        runningDirection = -runningAngles[isStormCucco];
    }

    if ((isStormCucco == true) && ((self->runAwayTimer == 0) || (self->actor.bgCheckFlags & BGCHECKFLAG_WALL))) {
        self->runAwayTimer = 225;
        if (self->yawTimer == 0) {
            self->yawTimer = 105;
            self->yawTowardsPlayer = self->actor.yawTowardsPlayer;
        }
    }

    targetRotY = self->yawTowardsPlayer + runningDirection;
    Math_SmoothStepToS(&self->actor.world.rot.y, targetRotY, 3, self->unk300, 0);
    Math_ApproachF(&self->unk300, 3000.0f, 1.0f, 500.0f);
    EnNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_SLOW_FORFLAPPING);
}

void EnNiw_Thrown(EnNiw* self, PlayState* play) {
    if (self->unk2EC == 0) {
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            // wait until back on floor
            return;
        }
        self->unk2EC = 1;
        self->hoppingTimer = 120;
        self->actor.speed = 0.0f;
        self->actor.velocity.y = 4.0f;
    } else {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.velocity.y = 4.0f; // vertical hop
            self->sfxTimer1 = 0;
            self->unk29E = 1;
        }
        if (self->hoppingTimer == 0) {
            self->runAwayTimer = 150;
            self->heldTimer = 0;
            self->unk2EC = 0;
            EnNiw_SetupRunAway(self);
            return;
        }
    }

    if (Actor_HasParent(&self->actor, play)) {
        // picked up again before could run off
        Actor_PlaySfx(&self->actor, NA_SE_EV_CHICKEN_CRY_M); // crow
        self->sfxTimer1 = 45;
        self->unk2EC = 0;
        self->actor.speed = 0.0f;
        self->heldTimer = 45;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->niwState = NIW_STATE_HELD;
        self->actionFunc = EnNiw_Held;
    } else {
        if (self->hoppingTimer > 8) {
            Actor_OfferCarry(&self->actor, play);
        }
        EnNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_AND_WAVING);
    }
}

void EnNiw_LandBeforeIdle(EnNiw* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnNiw_SetupIdle(self);
    }
}

#ifdef NON_MATCHING
// 7 words off, compiler: struct-vfp: in NIW_ANIM_PECKING_AND_WAVING the game stores targetLimbRots[7] and [8] with one
// VSTMIA after [5] and [6]; armcc stores the four one by one (any order of the four statements is 6 or 7 off). MM3D's
// ends after the switch (mm's Math_ApproachF calls are not in it) and its timers are x1.5.
void EnNiw_AnimateWingHead(EnNiw* self, PlayState* play, s16 animIndex) {
    if (self->unkTimer24C == 0) {
        // targetLimbRots[0] is bodyRotY
        if (animIndex == NIW_ANIM_STILL) {
            self->targetLimbRots[0] = 0.0f;
        } else {
            self->targetLimbRots[0] = -10000.0f;
        }

        self->unk292 += 1;
        self->unkTimer24C = 5;
        if ((self->unk292 % 2) == 0) {
            self->targetLimbRots[0] = 0.0f;
            if (animIndex == NIW_ANIM_STILL) {
                self->unkTimer24C = (s32)(Rand_ZeroFloat(30.0f) * 3.0f / 2.0f + 0.5f);
            }
        }
    }

    if (self->unkTimer24E == 0) {
        self->unkToggle296++;
        self->unkToggle296 &= 1;

        switch (animIndex) {
            case NIW_ANIM_STILL:
                self->targetLimbRots[2] = 0.0f; // both wingRotZ
                self->targetLimbRots[1] = 0.0f;
                break;

            case NIW_ANIM_HEAD_PECKING:
                self->unkTimer24E = 5;
                self->targetLimbRots[2] = 7000.0f; // both wingRotZ
                self->targetLimbRots[1] = 7000.0f;
                if (self->unkToggle296 == 0) {
                    self->targetLimbRots[2] = 0.0f; // both wingRotZ
                    self->targetLimbRots[1] = 0.0f;
                }
                break;

            case NIW_ANIM_PECKING_AND_WAVING:
                self->unkTimer24E = 3;
                self->targetLimbRots[2] = -10000.0f; // both wingRotZ
                self->targetLimbRots[1] = -10000.0f;
                self->targetLimbRots[7] = 25000.0f; // both wingRotY
                self->targetLimbRots[5] = 25000.0f;
                self->targetLimbRots[8] = 6000.0f; // both wingRotX
                self->targetLimbRots[6] = 6000.0f;
                if (self->unkToggle296 == 0) {
                    self->targetLimbRots[7] = 8000.0f; // both wingRotY
                    self->targetLimbRots[5] = 8000.0f;
                }
                break;

            case NIW_ANIM_PECKING_AND_FORFLAPPING:
                self->unkTimer24E = 3;
                self->targetLimbRots[5] = 10000.0f; // both wingRotY
                self->targetLimbRots[7] = 10000.0f;
                if (self->unkToggle296 == 0) {
                    self->targetLimbRots[5] = 3000.0f; // both wingRotY
                    self->targetLimbRots[7] = 3000.0f;
                }
                break;

            case NIW_ANIM_FREEZE:
                self->unkTimer24C = 8;
                break;

            case NIW_ANIM_PECKING_SLOW_FORFLAPPING:
                self->unkTimer24E = 8;
                self->targetLimbRots[5] = 14000.0f; // both wingRotY
                self->targetLimbRots[7] = 14000.0f;
                if (self->unkToggle296 == 0) {
                    self->targetLimbRots[5] = 10000.0f; // both wingRotY
                    self->targetLimbRots[7] = 10000.0f;
                }
                break;

            default:
                break;
        }
    }
}
#endif
}
