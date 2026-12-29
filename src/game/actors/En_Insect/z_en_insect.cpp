/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Insect/z_en_insect.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's steps and timers
 * for 30 frames a second (timers 1.5 times mm's, steps 2/3 of mm's): EnInsect_Drown turns by 333 and 133 (mm's 500
 * and 200) and shrinks by 0.00005f * 2 / 3, computing the new scale first; EnInsect_Caught waits for 30 (mm's 20) and
 * grows by 0.001f * 2 / 3; EnInsect_SetupCaught waits 300 (mm's 200) at play speed 0.3f * 2 / 3; EnInsect_SetupDig
 * waits 90 (mm's 60) at play speed 1.9f * 2 / 3; EnInsect_Dig shrinks by 0.0002f * 2 / 3, sinks by 0.8f * 2 / 3 and
 * kicks up dust while its timer is over 30 (mm's 20); EnInsect_SetupDrown waits 150 (mm's 100); EnInsect_WalkOnWater
 * speeds up while its timer is over 120 (mm's 80), rises by 2/3 of depthInWater and draws its turns from FUN_00376320
 * (mm's Rand_S16Offset); EnInsect_Crawl and EnInsect_RunFromPlayer turn home under 6 (mm's 4); every play speed is mm's
 * times 2 / 3; EnInsect_UpdateCrawlSfx's delay is at least 3 (mm's 2); up to 6 bugs (mm's 4) may be caught in a frame.
 * EnInsect_SetupSlowDown is static (MM3D inlines it) and draws its timer from FUN_001f7488, MM3D's frame-scaled
 * Rand_S16Offset; SkelAnime_Update is FUN_004cfab0. EnInsect_Crawl and EnInsect_SlowDown call MM3D's out-of-line
 * copies of the setups they do not inline (FUN_002ae828, FUN_002adce4 and EnInsect_SetupWalkOnWater,
 * z_en_insect_2.cpp). EnInsect_Init builds the skeleton with FUN_004e7848 (skeleton 50 and animation 15, indices)
 * where mm calls SkelAnime_Init, starts the animation with FUN_0046bf8c (mm's Animation_Change), sets bit 3 of the
 * actor's unk_020[0] and the culling flag, truncates the
 * sphere's radius to s16 (MM3D's radius is a float), reads insectFlags once for both tests (mm reads it twice), and
 * its lifeTimer comes from FUN_001f7488 (mm's Rand_S16Offset). EnInsect_InitFlags, EnInsect_SetupCrawl and
 * EnInsect_SetupRunFromPlayer are static: MM3D inlines them. FUN_003a052c also frees the skeleton
 * (FUN_001fd148); EnInsect_Draw draws it at the actor's modelMtx with SkelAnime_DrawOpa. sCaughtCount lives in
 * PlayState (unk_CE14); EnInsect_Dig's sAccel is built on first use (a Vec3fCtor; mm's is constant file data).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Insect/z_en_insect.h"

extern "C" {

static ColliderJntSphElementInit sJntSphElementsInit[1] = {
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0x00000000, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_NONE,
            OCELEM_ON,
        },
        { 0, { { 0, 0, 0 }, 5 }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_NONE,
        OC1_ON | OC1_TYPE_PLAYER | OC1_TYPE_1,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static u16 sInitInsectFlags[] = { 0, INSECT_FLAG_0 | INSECT_FLAG_IS_SHORT_LIVED };

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 10, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 700, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 20, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 30, ICHAIN_STOP),
};

static void EnInsect_InitFlags(EnInsect* self) {
    self->insectFlags = sInitInsectFlags[self->actor.params & 1];
}

static f32 EnInsect_XZDistanceSquared(Vec3f* arg0, Vec3f* arg1) {
    return SQ(arg0->x - arg1->x) + SQ(arg0->z - arg1->z);
}

static s32 EnInsect_InBottleRange(EnInsect* self, PlayState* play) {
    s32 pad;
    Player* player = GET_PLAYER(play);
    Vec3f pos;

    if (self->actor.xzDistToPlayer < 32.0f) {
        pos.x = player->actor.world.pos.x + (Math_SinS(BINANG_ROT180(self->actor.yawTowardsPlayer)) * 16.0f);
        pos.y = player->actor.world.pos.y;
        pos.z = player->actor.world.pos.z + (Math_CosS(BINANG_ROT180(self->actor.yawTowardsPlayer)) * 16.0f);
        if (EnInsect_XZDistanceSquared(&pos, &self->actor.world.pos) <= SQ(20.0f)) {
            return true;
        }
    }
    return false;
}

static void EnInsect_UpdateCrawlSfx(EnInsect* self) {
    if (self->crawlSoundDelay > 0) {
        self->crawlSoundDelay--;
        return;
    }

    Actor_PlaySfx(&self->actor, NA_SE_EN_MUSI_WALK);

    self->crawlSoundDelay = 3.0f / CLAMP_MIN(self->skelAnime.unk_3C.playSpeed, 0.1f);
    if (self->crawlSoundDelay < 3) {
        self->crawlSoundDelay = 3;
    }
}

static void EnInsect_SetupSlowDown(EnInsect* self) {
    self->actionTimer = FUN_001f7488(5, 35);
    self->actionFunc = EnInsect_SlowDown;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

static void EnInsect_SetupCrawl(EnInsect* self) {
    self->actionTimer = FUN_001f7488(10, 45);
    self->actionFunc = EnInsect_Crawl;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

static void EnInsect_SetupRunFromPlayer(EnInsect* self) {
    self->actionTimer = FUN_001f7488(10, 40);
    self->actionFunc = EnInsect_RunFromPlayer;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

static void EnInsect_SetupCaught(EnInsect* self) {
    self->actionTimer = 300;
    Actor_SetScale(&self->actor, 0.001f);
    self->actor.draw = NULL;
    self->actor.speed = 0.0f;
    self->skelAnime.unk_3C.playSpeed = 0.3f * 2.0f / 3.0f;
    self->actionFunc = EnInsect_Caught;
    self->insectFlags &= ~INSECT_FLAG_CRAWLING;
}

static void EnInsect_SetupDig(EnInsect* self) {
    self->actionTimer = 90;
    self->skelAnime.unk_3C.playSpeed = 1.9f * 2.0f / 3.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_STALTURA_BOUND);
    Math_Vec3f_Copy(&self->actor.home.pos, &self->actor.world.pos);
    self->actionFunc = EnInsect_Dig;
    self->insectFlags &= ~INSECT_FLAG_CRAWLING;
    self->insectFlags |= INSECT_FLAG_UNCATCHABLE;
}

static void EnInsect_SetupDrown(EnInsect* self) {
    self->actionTimer = 150;
    self->actor.velocity.y = 0.0f;
    self->actor.speed = 0.0f;
    self->actor.terminalVelocity = -0.8f;
    self->actor.gravity = -0.04f;
    self->insectFlags &= ~INSECT_FLAG_0;
    self->actionFunc = EnInsect_Drown;
    self->insectFlags &= ~INSECT_FLAG_CRAWLING;
    self->insectFlags |= INSECT_FLAG_UNCATCHABLE;
}

#ifdef NON_MATCHING
// 2 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnInsect_Init(Actor* thisx, PlayState* play) {
    EnInsect* self = (EnInsect*)thisx;
    f32 rand;
    u16 flags;

    self->actor.world.rot.y = Rand_Next() & 0xFFFF;
    self->actor.home.rot.y = self->actor.world.rot.y;
    self->actor.shape.rot.y = self->actor.world.rot.y;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    EnInsect_InitFlags(self);

    FUN_004e7848(&self->actor, play, &self->skelAnime, GAMEPLAY_KEEP_SKEL_0527A0, GAMEPLAY_KEEP_ANIM_05140C,
                 self->jointTable, self->morphTable, BUG_LIMB_MAX);
    FUN_0046bf8c(&self->skelAnime, GAMEPLAY_KEEP_ANIM_05140C, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP_INTERP, 0.0f);
    self->actor.unk_020[0] |= 8;
    Collider_InitJntSph(play, &self->collider);
    Collider_SetJntSph(play, &self->collider, &self->actor, &sJntSphInit, self->colliderElements);

    {
        ColliderJntSphElement* jntSphElem = &self->collider.elements[0];

        jntSphElem->dim.worldSphere.radius = (s16)(jntSphElem->dim.modelSphere.radius * jntSphElem->dim.scale);
    }

    self->actor.colChkInfo.mass = 30;

    flags = self->insectFlags;
    if (flags & INSECT_FLAG_0) {
        self->actor.gravity = -0.2f;
        self->actor.terminalVelocity = -2.0f;
    }

    if (flags & INSECT_FLAG_IS_SHORT_LIVED) {
        self->lifeTimer = FUN_001f7488(200, 40);
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    }

    rand = Rand_ZeroOne();
    if (rand < 0.3f) {
        EnInsect_SetupSlowDown(self);
    } else if (rand < 0.4f) {
        EnInsect_SetupCrawl(self);
    } else {
        EnInsect_SetupRunFromPlayer(self);
    }
}
#endif

void FUN_003a052c(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnInsect* self = (EnInsect*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

#ifdef NON_MATCHING
// 33 words off: the game holds the skelAnime's playSpeed base (self + 0x2A4) in r6 for both playSpeed stores and
// copies self into r7 for the inlined EnInsect_SetupCrawl (push r4-r8).
void EnInsect_SlowDown(EnInsect* self, PlayState* play) {
    f32 playSpeed;

    Math_SmoothStepToF(&self->actor.speed, 0.0f, 0.1f, 0.5f, 0.0f);

    playSpeed = (Rand_ZeroOne() * 0.8f) + (self->actor.speed * 1.2f);
    self->skelAnime.unk_3C.playSpeed = CLAMP(playSpeed, 0.0f, 1.9f) * 2.0f / 3.0f;

    FUN_004cfab0(&self->skelAnime);
    self->actor.shape.rot.y = self->actor.world.rot.y;

    if (self->actionTimer <= 0) {
        EnInsect_SetupCrawl(self);
    }

    if ((self->insectFlags & INSECT_FLAG_IS_SHORT_LIVED) && (self->lifeTimer <= 0)) {
        EnInsect_SetupDig(self);
    } else if ((self->insectFlags & INSECT_FLAG_0) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH)) {
        EnInsect_SetupWalkOnWater(self);
    } else if (self->actor.xzDistToPlayer < 40.0f) {
        FUN_002adce4(self);
    }
}
#endif

#ifdef NON_MATCHING
// 19 words off: the game holds the skelAnime's playSpeed base (self + 0x2A4) in r6 for both playSpeed stores.
void EnInsect_Crawl(EnInsect* self, PlayState* play) {
    s32 pad;
    f32 playSpeed;
    s16 yaw;

    Math_SmoothStepToF(&self->actor.speed, 1.5f, 0.1f, 0.5f, 0.0f);

    if ((EnInsect_XZDistanceSquared(&self->actor.world.pos, &self->actor.home.pos) > SQ(40.0f)) ||
        (self->actionTimer < 6)) {
        yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.home.pos);
        Math_ScaledStepToS(&self->actor.world.rot.y, yaw, 2000);
    } else if ((self->actor.child != NULL) && (&self->actor != self->actor.child)) {
        yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.child->world.pos);
        Math_ScaledStepToS(&self->actor.world.rot.y, yaw, 2000);
    }

    self->actor.shape.rot.y = self->actor.world.rot.y;

    playSpeed = self->actor.speed * 1.4f;
    self->skelAnime.unk_3C.playSpeed = CLAMP(playSpeed, 0.7f, 1.9f) * 2.0f / 3.0f;
    FUN_004cfab0(&self->skelAnime);

    if (self->actionTimer <= 0) {
        FUN_002ae828(self);
    }

    if ((self->insectFlags & INSECT_FLAG_IS_SHORT_LIVED) && (self->lifeTimer <= 0)) {
        EnInsect_SetupDig(self);
    } else if ((self->insectFlags & INSECT_FLAG_0) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH)) {
        EnInsect_SetupWalkOnWater(self);
    } else if (self->actor.xzDistToPlayer < 40.0f) {
        FUN_002adce4(self);
    }
}
#endif

#ifdef NON_MATCHING
// 77 words off: the game holds the skelAnime's playSpeed base in a register and inlines EnInsect_SetupWalkOnWater
// (this file calls MM3D's out-of-line copy). play->state.frames is converted to N64 frames for each test.
void EnInsect_RunFromPlayer(EnInsect* self, PlayState* play) {
    s32 pad;
    f32 playSpeed;
    s16 yaw;
    s32 playerIsClose = self->actor.xzDistToPlayer < 40.0f;

    Math_SmoothStepToF(&self->actor.speed, 1.8f, 0.1f, 0.5f, 0.0f);

    if ((EnInsect_XZDistanceSquared(&self->actor.world.pos, &self->actor.home.pos) > SQ(160.0f)) ||
        (self->actionTimer < 6)) {
        Math_ScaledStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.home.pos),
                           2000);
    } else if (playerIsClose) {
        yaw = BINANG_ROT180(self->actor.yawTowardsPlayer);
        if ((STEP_30FPS(play->frames) & 0x10) != 0) {
            if ((STEP_30FPS(play->frames) & 0x20) != 0) {
                yaw += 0x1555;
            }
        } else if ((STEP_30FPS(play->frames) & 0x20) != 0) {
            yaw -= 0x1555;
        }

        Math_ScaledStepToS(&self->actor.world.rot.y, yaw, 2000);
    }

    self->actor.shape.rot.y = self->actor.world.rot.y;

    playSpeed = self->actor.speed * 1.6f;
    self->skelAnime.unk_3C.playSpeed = CLAMP(playSpeed, 0.8f, 1.9f) * 2.0f / 3.0f;
    FUN_004cfab0(&self->skelAnime);

    if ((self->actionTimer <= 0) || !playerIsClose) {
        EnInsect_SetupSlowDown(self);
    } else if ((self->insectFlags & INSECT_FLAG_0) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH)) {
        EnInsect_SetupWalkOnWater(self);
    }
}
#endif

#ifdef NON_MATCHING
// About 5 words off. It matches with the new scale held in a local that mm does not have, which is steering
// (CONTRIBUTING section 6).
void EnInsect_Caught(EnInsect* self, PlayState* play) {
    if ((self->actionTimer == 30) && !(self->insectFlags & INSECT_FLAG_IS_SHORT_LIVED)) {
        self->actor.draw = EnInsect_Draw;
    } else if (self->actionTimer == 0) {
        if (self->insectFlags & INSECT_FLAG_IS_SHORT_LIVED) {
            Actor_Kill(&self->actor);
            return;
        }

        Actor_SetScale(&self->actor, 0.01f);
        EnInsect_SetupSlowDown(self);
    } else if (self->actionTimer < 30) {
        Actor_SetScale(&self->actor, CLAMP_MAX(self->actor.scale.x + 0.001f * (2.0f / 3), 0.01f));
        FUN_004cfab0(&self->skelAnime);
    }
}
#endif

#ifdef NON_MATCHING
// 9 words off: play and the yaw sit in r5 and r7 where the game has r7 and r6, and the game ends with a tail call of
// Actor_Kill where armcc calls it conditionally.
void EnInsect_Dig(EnInsect* self, PlayState* play) {
    f32 scale;

    Math_SmoothStepToF(&self->actor.speed, 0.0f, 0.1f, 0.5f, 0.0f);
    Math_StepToS(&self->actor.shape.rot.x, 0x2AAA, 0x160);
    scale = self->actor.scale.x - 0.0002f * 2.0f / 3.0f;
    Actor_SetScale(&self->actor, CLAMP_MIN(scale, 0.001f));

    self->actor.shape.yOffset -= 0.8f * 2.0f / 3.0f;
    self->actor.world.pos.x = (Rand_ZeroOne() + self->actor.home.pos.x) - 0.5f;
    self->actor.world.pos.z = (Rand_ZeroOne() + self->actor.home.pos.z) - 0.5f;

    FUN_004cfab0(&self->skelAnime);

    if ((self->actionTimer > 30) && (Rand_ZeroOne() < 0.1f)) {
        static Vec3fCtor sAccel(0.0f, 0.0f, 0.0f);
        Vec3f velocity;

        velocity.x = Math_SinS(self->actor.shape.rot.y) * -0.6f;
        velocity.y = Math_SinS(self->actor.shape.rot.x) * 0.6f;
        velocity.z = Math_CosS(self->actor.shape.rot.y) * -0.6f;
        func_800B1210(play, &self->actor.world.pos, &velocity, &sAccel, (Rand_ZeroOne() * 5.0f) + 8.0f,
                      (Rand_ZeroOne() * 5.0f) + 8.0f);
    }

    if (self->actionTimer <= 0) {
        Actor_Kill(&self->actor);
    }
}
#endif

#ifdef NON_MATCHING
// 106 words off: the game keeps play in r7 and the skelAnime's playSpeed base in r6, and reads the timer for
// the play speed clamp once; armcc's frame is 4 bytes smaller.
void EnInsect_WalkOnWater(EnInsect* self, PlayState* play) {
    s32 pad[2];
    s16 temp;
    f32 playSpeed;
    Vec3f ripplePos;

    if (self->actionTimer > 120) {
        Math_StepToF(&self->actor.speed, 0.6f, 0.08f);
    } else {
        Math_StepToF(&self->actor.speed, 0.0f, 0.02f);
    }

    self->actor.velocity.y = 0.0f;
    self->actor.world.pos.y += self->actor.depthInWater * (2.0f / 3.0f);

    playSpeed = self->actionTimer * 0.018f;
    self->skelAnime.unk_3C.playSpeed = CLAMP(playSpeed, 0.1f, 1.9f) * 2.0f / 3.0f;
    FUN_004cfab0(&self->skelAnime);

    if (self->actionTimer > 120) {
        self->unk_30E += FUN_00376320(-50, 100);
        self->unk_310 += FUN_00376320(-300, 600);
    }

    temp = self->skelAnime.unk_3C.playSpeed * 200.0f;
    self->unk_30E = CLAMP(self->unk_30E, -temp, temp);
    self->actor.world.rot.y += self->unk_30E;

    temp = self->skelAnime.unk_3C.playSpeed * 1000.0f;
    self->unk_310 = CLAMP(self->unk_310, -temp, temp);

    self->actor.shape.rot.y += self->unk_310;
    Math_ScaledStepToS(&self->actor.world.rot.x, 0, 3000);
    self->actor.shape.rot.x = self->actor.world.rot.x;

    if (Rand_ZeroOne() < 0.03f) {
        CopyF32(&ripplePos.x, &self->actor.world.pos.x);
        ripplePos.y = self->actor.world.pos.y + self->actor.depthInWater;
        CopyF32(&ripplePos.z, &self->actor.world.pos.z);
        EffectSsGRipple_Spawn(play, &ripplePos, 40, 200, 4);
    }

    if ((self->actionTimer <= 0) || ((self->insectFlags & INSECT_FLAG_IS_SHORT_LIVED) && (self->lifeTimer <= 0))) {
        EnInsect_SetupDrown(self);
    } else if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH)) {
        EnInsect_SetupSlowDown(self);
    }
}
#endif

#ifdef NON_MATCHING
// 4 words off: rot.y's sum lands in r2 rather than r1, and the clamp's bit pattern is loaded before its store.
void EnInsect_Drown(EnInsect* self, PlayState* play) {
    f32 scale = self->actor.scale.x - 0.00005f * (2.0f / 3);

    self->actor.shape.rot.x -= 333;
    self->actor.shape.rot.y += 133;
    Actor_SetScale(&self->actor, CLAMP_MIN(scale, 0.001f));

    if ((self->actor.depthInWater > 5.0f) && (self->actor.depthInWater < 30.0f) && (Rand_ZeroOne() < 0.3f)) {
        EffectSsBubble_Spawn(play, &self->actor.world.pos, -5.0f, 5.0f, 5.0f, (Rand_ZeroOne() * 0.04f) + 0.02f);
    }

    if (self->actionTimer <= 0) {
        Actor_Kill(&self->actor);
    }
}
#endif

#ifdef NON_MATCHING
// 89 words off: the game holds the skelAnime's playSpeed base (self + 0x2A4) in r6, loads the player from
// play + 0x20DC through a pool literal, and calls the crawl sound's Actor_PlaySfx before its delay test.
void EnInsect_Update(Actor* thisx, PlayState* play) {
    EnInsect* self = (EnInsect*)thisx;
    s32 updBgCheckInfoFlags;

    if ((self->actor.child != NULL) && (self->actor.child->update == NULL) && (&self->actor != self->actor.child)) {
        self->actor.child = NULL;
    }

    if (self->actionTimer > 0) {
        self->actionTimer--;
    }

    if (self->lifeTimer > 0) {
        self->lifeTimer--;
    }

    self->actionFunc(self, play);

    if (self->actor.update != NULL) {
        Actor_MoveWithGravity(&self->actor);
        if (self->insectFlags & INSECT_FLAG_CRAWLING) {
            if (self->insectFlags & INSECT_FLAG_0) {
                if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
                    EnInsect_UpdateCrawlSfx(self);
                }
            } else {
                EnInsect_UpdateCrawlSfx(self);
            }
        }

        updBgCheckInfoFlags = 0;
        if (self->insectFlags & INSECT_FLAG_0) {
            updBgCheckInfoFlags = UPDBGCHECKINFO_FLAG_4;
        }

        if (updBgCheckInfoFlags != 0) {
            updBgCheckInfoFlags |= UPDBGCHECKINFO_FLAG_40;
            Actor_UpdateBgCheckInfo(play, &self->actor, 8.0f, 5.0f, 0.0f, updBgCheckInfoFlags);
        }

        if (Actor_HasParent(&self->actor, play)) {
            self->actor.parent = NULL;
            EnInsect_SetupCaught(self);
        } else if ((self->actor.xzDistToPlayer < 50.0f) && (self->actionFunc != EnInsect_Caught)) {
            if (!(self->insectFlags & INSECT_FLAG_SOIL_CLOSE) && (self->lifeTimer < 180)) {
                ColliderJntSphElement* jntSphElem = &self->collider.elements[0];

                CopyF32(&jntSphElem->dim.worldSphere.center.x, &self->actor.world.pos.x);
                CopyF32(&jntSphElem->dim.worldSphere.center.y, &self->actor.world.pos.y);
                CopyF32(&jntSphElem->dim.worldSphere.center.z, &self->actor.world.pos.z);
                FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
            }

            if (!(self->insectFlags & INSECT_FLAG_UNCATCHABLE) && (play->unk_CE14 < 6) &&
                EnInsect_InBottleRange(self, play) && Actor_OfferGetItem(&self->actor, play, GI_MAX, 60.0f, 30.0f)) {
                play->unk_CE14++;
            }
        }

        Actor_SetFocus(&self->actor, 0.0f);
    }
}
#endif

void EnInsect_Draw(Actor* thisx, PlayState* play) {
    EnInsect* self = (EnInsect*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
    play->unk_CE14 = 0;
}
}
