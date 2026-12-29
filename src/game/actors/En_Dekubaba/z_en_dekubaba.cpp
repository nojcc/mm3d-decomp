/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's timer counts 30 frames a second, so the head's arc reads it
 * scaled by 2/3 and rounded to mm's count; EnDekubaba_SetupHit's stun lasts 63 frames, mm's 42, and its other color
 * filter and its spark alpha (3.0f, mm's 2.0f) are MM3D's own.
 * EnDekubaba_ShrinkDie turns by 0x12F5 a frame (mm's 0x1C70 scaled by 2/3) and passes -1 for
 * EffectSsHahen_SpawnBurst's display list (mm's NULL).
 * EnDekubaba_StunnedVertical inlines two setups with MM3D's timers, 12 and 14 (0x2A67CC, 0x2A67F8; mm 8 and 9), and the
 * second sets the play speed first (0x2A67F4).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Dekubaba/z_en_dekubaba.h"

extern "C" {

#ifdef NON_MATCHING
// 133 words off, 3 instructions short: MM3D computes &stemSectionAngle[0] once into r3 ahead of the branches and copies
// it to r0 for each call, which takes fp and shifts the registers of every branch after it.
void EnDekubaba_Retract(EnDekubaba* self, PlayState* play) {
    f32 headDistHorizontal;
    f32 headDistVertical;
    f32 xShift;
    f32 zShift;
    f32 frames;

    if (self->timer != 0) {
        self->timer--;
    }

    FUN_004cfab0(&self->skelAnime);

    self->actor.scale.x = self->actor.scale.y = self->actor.scale.z =
        self->size * ((0.5f + self->timer * (1.0f / 30)) * 0.01f);
    Math_ScaledStepToS(&self->actor.shape.rot.x, -0x4000, 0x300);

    frames = (s32)((self->timer > 0) ? (self->timer * 2.0f / 3.0f + 0.5f) : (self->timer * 2.0f / 3.0f - 0.5f));
    headDistVertical = (Math_SinF(CLAMP_MAX(frames * 0.033f, 0.7f) * M_PIf) * 32.0f) + 14.0f;

    if (self->actor.shape.rot.x < -0x38E3) {
        headDistHorizontal = 0.0f;
    } else if (self->actor.shape.rot.x < -0x238E) {
        Math_ScaledStepToS(&self->stemSectionAngle[0], -0x4000, 0x555);
        headDistHorizontal = Math_CosS(self->stemSectionAngle[0]) * 20.0f;
    } else if (self->actor.shape.rot.x < -0xE38) {
        Math_ScaledStepToS(&self->stemSectionAngle[0], -0x5555, 0x555);
        Math_ScaledStepToS(&self->stemSectionAngle[1], -0x4000, 0x555);
        Math_ScaledStepToS(&self->stemSectionAngle[2], -0x4000, 0x333);

        headDistHorizontal = 20.0f * (Math_CosS(self->stemSectionAngle[0]) + Math_CosS(self->stemSectionAngle[1])) +
                             (headDistVertical -
                              20.0f * (-Math_SinS(self->stemSectionAngle[0]) - Math_SinS(self->stemSectionAngle[1]))) *
                                 Math_CosS(self->stemSectionAngle[2]) / -Math_SinS(self->stemSectionAngle[2]);
    } else {
        Math_ScaledStepToS(&self->stemSectionAngle[0], -0x5555, 0x555);
        Math_ScaledStepToS(&self->stemSectionAngle[1], -0x5555, 0x333);
        Math_ScaledStepToS(&self->stemSectionAngle[2], -0x4000, 0x333);

        headDistHorizontal = 20.0f * (Math_CosS(self->stemSectionAngle[0]) + Math_CosS(self->stemSectionAngle[1])) +
                             (headDistVertical -
                              20.0f * (-Math_SinS(self->stemSectionAngle[0]) - Math_SinS(self->stemSectionAngle[1]))) *
                                 Math_CosS(self->stemSectionAngle[2]) / -Math_SinS(self->stemSectionAngle[2]);
    }

    self->actor.world.pos.y = self->actor.home.pos.y + (headDistVertical * self->size);
    xShift = headDistHorizontal * self->size * Math_SinS(self->actor.shape.rot.y);
    zShift = headDistHorizontal * self->size * Math_CosS(self->actor.shape.rot.y);
    self->actor.world.pos.x = self->actor.home.pos.x + xShift;
    self->actor.world.pos.z = self->actor.home.pos.z + zShift;

    EffectSsHahen_SpawnBurst(play, &self->actor.home.pos, self->size * 3.0f, 0, self->size * 12.0f, self->size * 5.0f,
                             1, HAHEN_OBJECT_DEFAULT, 10, -1);
    if (self->timer == 0) {
        EnDekubaba_SetupWait(self);
    }
}
#endif

void EnDekubaba_SetupPrepareLunge(EnDekubaba* self) {
    self->timer = 12;
    FUN_004f7144(&self->skelAnime, 0.0f);
    self->actionFunc = EnDekubaba_PrepareLunge;
}

static void EnDekubaba_SetupRecover(EnDekubaba* self) {
    FUN_004f7144(&self->skelAnime, -1.0f);
    self->timer = 14;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = EnDekubaba_Recover;
}

void EnDekubaba_Sway(EnDekubaba* self, PlayState* play) {
    s16 angleToVertical;

    FUN_004cfab0(&self->skelAnime);
    Math_ScaledStepToS(&self->actor.shape.rot.x, self->stemSectionAngle[0], 0x71C);
    Math_ScaledStepToS(self->stemSectionAngle, self->stemSectionAngle[1], 0x71C);
    Math_ScaledStepToS(&self->stemSectionAngle[1], self->stemSectionAngle[2], 0x71C);
    if (Math_ScaledStepToS(&self->stemSectionAngle[2], self->targetSwayAngle, 0x71C)) {
        self->targetSwayAngle = -0x4000 - (s32)((self->targetSwayAngle + 0x4000) * 0.8f);
    }

    angleToVertical = self->targetSwayAngle + 0x4000;

    if (ABS_ALT(angleToVertical) < 0x100) {
        self->collider.base.acFlags |= AC_ON;
        if (self->actor.xzDistToPlayer < (80.0f * self->size)) {
            EnDekubaba_SetupPrepareLunge(self);
        } else {
            EnDekubaba_SetupRecover(self);
        }
    }
    EnDekubaba_UpdateHeadPosition(self);
}

#ifdef NON_MATCHING
// EnDekubaba_Recover is 4 words off: MM3D loads gEnDekubabaFastChompAnim from the unit's section base (base + 4), as
// in EnDekubaba_Lunge below.
static void EnDekubaba_SetupDecideLunge(EnDekubaba* self) {
    self->timer = FUN_00240c08(&self->skelAnime, gEnDekubabaFastChompAnim) * 2 * 3.0f / 2.0f + 0.5f;
    FUN_005153c0(&self->skelAnime, &gEnDekubabaFastChompAnim, -3.0f);
    self->actionFunc = EnDekubaba_DecideLunge;
}

void EnDekubaba_Recover(EnDekubaba* self, PlayState* play) {
    s32 anyStepsDone;

    SkelAnime_Update(&self->skelAnime);

    if (self->timer > 12) {
        anyStepsDone = Math_SmoothStepToS(&self->actor.shape.rot.x, 0x1800, 1, 0x11C6, 0x71C);
        anyStepsDone |= Math_SmoothStepToS(&self->stemSectionAngle[0], -0x1555, 1, 0xAAA, 0x71C);
        anyStepsDone |= Math_SmoothStepToS(&self->stemSectionAngle[1], -0x38E3, 1, 0xE38, 0x71C);
        anyStepsDone |= Math_SmoothStepToS(&self->stemSectionAngle[2], -0x5C71, 1, 0x11C6, 0x71C);
        if (!anyStepsDone) {
            self->timer = 12;
        }
    } else {
        if (self->timer != 0) {
            self->timer--;
        }

        if (self->timer == 0) {
            EnDekubaba_SetupDecideLunge(self);
        }
    }

    EnDekubaba_UpdateHeadPosition(self);
}
#endif

static void EnDekubaba_SetupLunge(EnDekubaba* self) {
    Animation_PlayOnce(&self->skelAnime, &gDekuBabaPauseChompAnim);
    self->timer = 0;
    self->actionFunc = EnDekubaba_Lunge;
}

void EnDekubaba_PrepareLunge(EnDekubaba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->timer != 0) {
        self->timer--;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.x, 0x1800, 2, 0xE38, 0x71C);
    Math_ApproachS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&self->actor.home.pos, &player->actor.world.pos), 2, 0xE38);
    Math_ScaledStepToS(self->stemSectionAngle, 0xAAA, 0x444);
    Math_ScaledStepToS(&self->stemSectionAngle[1], -0x4718, 0x888);
    Math_ScaledStepToS(&self->stemSectionAngle[2], -0x6AA4, 0x888);

    if (self->timer == 0) {
        EnDekubaba_SetupLunge(self);
    }

    EnDekubaba_UpdateHeadPosition(self);
}

void EnDekubaba_DeadStickDrop(EnDekubaba* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }

    if (Actor_HasParent(&self->actor, play) || (self->timer == 0)) {
        Actor_Kill(&self->actor);
        return;
    }

    Actor_OfferGetItemNearby(&self->actor, play, GI_DEKU_STICKS_1);
}

#ifdef NON_MATCHING
// 18 words off: MM3D's unit holds the animation handles and the dust colors in its own data and reaches them from
// one section base (the handle at base + 8, the primary color at the environment color - 4), where these externs take
// a literal each, which also moves every literal after them. Defining them here does not help: armcc gives data no
// function here reads (the word at 0x673094 and sInitChain, for EnDekubaba_Init) sections of their own, so the
// section the handles share starts at 0x673098, not 0x673094.
extern Color_RGBA8 sDustPrimColor; // mm's EnDekubaba_Lunge statics
extern Color_RGBA8 sDustEnvColor;

static void EnDekubaba_SetupPullBack(EnDekubaba* self) {
    FUN_0048e844(&self->skelAnime, &gDekuBabaPauseChompAnim, 1.0f, 15.0f,
                 FUN_00240c08(&self->skelAnime, gDekuBabaPauseChompAnim), ANIMMODE_ONCE, -3.0f);
    self->timer = 0;
    self->actionFunc = EnDekubaba_PullBack;
}

void EnDekubaba_Lunge(EnDekubaba* self, PlayState* play) {
    s32 allStepsDone;
    s16 curFrame10;
    Vec3f velocity;

    FUN_004cfab0(&self->skelAnime);

    if (self->timer == 0) {
        if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3)) {
            if (self->actor.params == DEKUBABA_BIG) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_DEKU_ATTACK);
            } else {
                Actor_PlaySfx(&self->actor, NA_SE_EN_MIZUBABA1_ATTACK);
            }
        }

        Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x222);

        curFrame10 = (s32)(FUN_004ab850(&self->skelAnime) * 10.0f);

        allStepsDone = true;
        allStepsDone &= Math_ScaledStepToS(&self->stemSectionAngle[0], -0xE38, curFrame10 + 0x38E);
        allStepsDone &= Math_ScaledStepToS(&self->stemSectionAngle[1], -0xE38, curFrame10 + 0x71C);
        allStepsDone &= Math_ScaledStepToS(&self->stemSectionAngle[2], -0xE38, curFrame10 + 0xE38);
        if (allStepsDone) {
            Animation_PlayLoopSetSpeed(&self->skelAnime, &gEnDekubabaFastChompAnim, 4.0f);
            velocity.x = Math_SinS(self->actor.shape.rot.y) * 5.0f;
            velocity.y = 0.0f;
            velocity.z = Math_CosS(self->actor.shape.rot.y) * 5.0f;
            func_800B0DE0(play, &self->actor.world.pos, &velocity, &gZeroVec3f, &sDustPrimColor, &sDustEnvColor, 1,
                          (s32)(self->size * 100.0f));
            self->timer = 1;
        }
    } else if (self->timer >= 17) {
        EnDekubaba_SetupPullBack(self);
    } else {
        self->timer++;

        if ((self->timer >= 6) && !Actor_IsFacingPlayer(&self->actor, 0x16C)) {
            Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xF, 0x71C);
        }

        if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3)) {
            if (self->actor.params == DEKUBABA_BIG) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_DEKU_MOUTH);
            } else {
                Actor_PlaySfx(&self->actor, NA_SE_EN_MIZUBABA1_MOUTH);
            }
        }
    }

    EnDekubaba_UpdateHeadPosition(self);
}
// EnDekubaba_DecideLunge is 11 words off: the same handle load, and the timer's conversion to mm's frames
// allocates its float registers in another order (the product lands in s2, not s0).
static inline s32 EnDekubaba_TimerFrames(s32 timer) {
    return (timer > 0) ? (timer * 2.0f / 3.0f + 0.5f) : (timer * 2.0f / 3.0f - 0.5f);
}

static void EnDekubaba_SetupRetract(EnDekubaba* self) {
    s32 i;

    FUN_0048e844(&self->skelAnime, &gEnDekubabaFastChompAnim, -1.5f,
                 FUN_00240c08(&self->skelAnime, gEnDekubabaFastChompAnim), 0.0f, ANIMMODE_ONCE, -3.0f);

    self->timer = 23;

    for (i = 2; i < 7; i++) {
        self->collider.elements[i].base.ocElemFlags &= ~OCELEM_ON;
    }

    self->actionFunc = EnDekubaba_Retract;
}

void EnDekubaba_DecideLunge(EnDekubaba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3)) {
        if (self->actor.params == DEKUBABA_BIG) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_DEKU_MOUTH);
        } else {
            Actor_PlaySfx(&self->actor, NA_SE_EN_MIZUBABA1_MOUTH);
        }
    }

    if (self->timer != 0) {
        self->timer--;
    }

    Math_ApproachS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&self->actor.home.pos, &player->actor.world.pos), 2,
                   (EnDekubaba_TimerFrames(self->timer) % 5) * 0x222);

    if (self->timer < 15) {
        self->stemSectionAngle[0] += 0xF3;
        self->stemSectionAngle[1] += 0xF3;
        self->stemSectionAngle[2] += 0x79;
        self->actor.shape.rot.x += 0x16C;
    } else if (self->timer < 30) {
        self->stemSectionAngle[0] -= 0xF3;
        self->stemSectionAngle[1] += 0xB6;
        self->actor.shape.rot.x += 0xF3;
    } else if (self->timer < 45) {
        self->stemSectionAngle[1] -= 0xB6;
        self->actor.shape.rot.x -= 0x79;
    } else {
        self->stemSectionAngle[1] -= 0x79;
        self->stemSectionAngle[2] += 0x79;
        self->actor.shape.rot.x -= 0xF3;
    }

    EnDekubaba_UpdateHeadPosition(self);

    if ((240.0f * self->size) < Math_Vec3f_DistXZ(&self->actor.home.pos, &player->actor.world.pos)) {
        EnDekubaba_SetupRetract(self);
    } else if ((self->timer == 0) || (self->actor.xzDistToPlayer < (80.0f * self->size))) {
        EnDekubaba_SetupPrepareLunge(self);
    }
}
#endif

void EnDekubaba_SetupHit(EnDekubaba* self, s32 hitType) {
    Animation_MorphToPlayOnce(&self->skelAnime, &gDekuBabaPauseChompAnim, -5.0f);
    self->timer = hitType;
    self->collider.base.acFlags &= ~AC_ON;
    Actor_SetScale(&self->actor, self->size * 0.01f);

    if (hitType == DEKUBABA_HIT_STUN_NUT) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 155, COLORFILTER_BUFFLAG_OPA, 63);
    } else if (hitType == DEKUBABA_HIT_STUN_ELECTRIC) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 155, COLORFILTER_BUFFLAG_OPA, 63);
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_LARGE;
        self->drawDmgEffScale = 0.75f;
        self->drawDmgEffAlpha = 3.0f;
    } else {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    }
    self->actionFunc = EnDekubaba_Hit;
}

void EnDekubaba_ShrinkDie(EnDekubaba* self, PlayState* play) {
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y, self->size * 5.0f);

    if (Math_StepToF(&self->actor.scale.x, self->size * 0.1f * 0.01f, self->size * 0.1f * 0.01f)) {
        func_800B1210(play, &self->actor.home.pos, &gZeroVec3f, &gZeroVec3f, (s32)(self->size * 500.0f),
                      (s32)(self->size * 100.0f));

        if (!self->actor.dropFlag) {
            Item_DropCollectible(play, &self->actor.world.pos, ITEM00_DEKU_NUTS_1);
            if (self->actor.params == DEKUBABA_BIG) {
                Item_DropCollectible(play, &self->actor.world.pos, ITEM00_DEKU_NUTS_1);
                Item_DropCollectible(play, &self->actor.world.pos, ITEM00_DEKU_NUTS_1);
            }
        } else {
            Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x30);
        }
        Actor_Kill(&self->actor);
    }

    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    CopyF32(&self->actor.scale.y, &self->actor.scale.z);
    self->actor.shape.rot.z += 0x12F5;
    EffectSsHahen_SpawnBurst(play, &self->actor.home.pos, self->size * 3.0f, 0, (s32)(self->size * 12.0f),
                             (s32)(self->size * 5.0f), 1, HAHEN_OBJECT_DEFAULT, 10, -1);
}

#ifdef NON_MATCHING
// EnDekubaba_Wait, with EnDekubaba_SetupGrow inlined: 3 words off. The game loads gEnDekubabaFastChompAnim as the
// unit's .data base (0x673094) + 4, which needs the unit's data from C; the extern is its own literal. MM3D's grow
// timer is 23 frames (mm 15).
static void EnDekubaba_SetupGrow(EnDekubaba* self) {
    s32 i;

    FUN_0048e844(&self->skelAnime, &gEnDekubabaFastChompAnim,
                 FUN_00240c08(&self->skelAnime, gEnDekubabaFastChompAnim) * (1.0f / 15), 0.0f,
                 FUN_00240c08(&self->skelAnime, gEnDekubabaFastChompAnim), ANIMMODE_ONCE, 0.0f);

    self->timer = 23;

    for (i = 2; i < 7; i++) {
        self->collider.elements[i].base.ocElemFlags |= OCELEM_ON;
    }

    self->collider.base.colMaterial = COL_MATERIAL_HIT6;
    self->collider.base.acFlags &= ~AC_HARD;
    Actor_PlaySfx(&self->actor, NA_SE_EN_DEKU_WAKEUP);
    self->actionFunc = EnDekubaba_Grow;
}

void EnDekubaba_Wait(EnDekubaba* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }

    CopyF32(&self->actor.world.pos.x, &self->actor.home.pos.x);
    CopyF32(&self->actor.world.pos.z, &self->actor.home.pos.z);
    self->actor.world.pos.y = self->actor.home.pos.y + 14.0f * self->size;

    if ((self->timer == 0) && (self->actor.xzDistToPlayer < (200.0f * self->size)) &&
        (fabsf(self->actor.playerHeightRel) < (30.0f * self->size))) {
        EnDekubaba_SetupGrow(self);
    }
}
#endif

static void EnDekubaba_DisableHitboxes(EnDekubaba* self) {
    s32 i;

    for (i = 1; i < 7; i++) {
        self->collider.elements[i].base.acElemFlags &= ~ACELEM_ON;
    }
}

void EnDekubaba_StunnedVertical(EnDekubaba* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (self->timer != 0) {
        self->timer--;
    }

    if (self->timer == 0) {
        EnDekubaba_DisableHitboxes(self);

        if (self->actor.xzDistToPlayer < (80.0f * self->size)) {
            EnDekubaba_SetupPrepareLunge(self);
        } else {
            EnDekubaba_SetupRecover(self);
        }
    }
}
}
