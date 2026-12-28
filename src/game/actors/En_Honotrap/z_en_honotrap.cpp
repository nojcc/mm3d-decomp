/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Honotrap/z_en_honotrap.c. Function body as mm's but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, and MM3D's timer of 120 where mm's is 80. EnHonotrap_EyeOpen and EnHonotrap_EyeOpen2 also set
 * the actor's colorFilterTimer to 60 each frame, which mm's do not; EnHonotrap_EyeAttack and EnHonotrap_EyeAttack2 do
 * too, and clear it to 0 when they move on to closing the eye (EyeAttack after setting actionFunc, EyeAttack2 before).
 * EnHonotrap_EyeClose sets the timer to 300 (mm's 200) and calls EnHonotrap_SetupEyeIdle, which MM3D keeps out of
 * line (0x3C1948). EnHonotrap_FlameGrow's inlined EnHonotrap_SetupFlameMove sets the timer to 240 (mm's 160) and gets
 * the distance from FUN_004f8534 (mm's Actor_WorldDistXYZToPoint); its EnHonotrap_SetupFlameDrop sets it to 60 (mm's
 * 40). EnHonotrap_FlameDrop adds 2/3 to velocity.y each frame (mm's 1.0f). EnHonotrap_FlameCollisionCheck holds
 * &collider.cyl in a local, collider, where mm has `s32 pad[3]` (the game keeps that address in one register for the
 * four calls); CollisionCheck_SetOC is FUN_002130a4.
 * EnHonotrap_Destroy is named by the destroy slot of the actor's profile (0x679024). MM3D also frees the eye types'
 * model (0x428800) and the flames' model pairs: six for a group (0x428804), one otherwise (0x4287CC).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnHonotrap_FlameGrow's `scale.z = scale.y = scale.x` is two CopyF32 from scale.x.
 */
#include "game/actors/En_Honotrap/z_en_honotrap.h"

extern "C" {

void EnHonotrap_SetupEyeIdle2(EnHonotrap* self) {
    self->eyeState = HONOTRAP_EYE_SHUT;
    self->timer = 120;
    self->unk2D8 = 0;
    self->actionFunc = EnHonotrap_EyeIdle2;
}
#ifdef NON_MATCHING
// EnHonotrap_EyeIdle is 3 words off: MM3D loads yawTowardsPlayer into r2 and shape.rot.y into r1 for the angle, where
// this loads them the other way round. Its timers are 1.5 times mm's: 300, 45 and a 60-frame red filter.
static void EnHonotrap_SetupEyeOpen(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeOpen;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 255, COLORFILTER_BUFFLAG_OPA, 60);
    self->timer = 45;
    Actor_PlaySfx(&self->actor, NA_SE_EV_RED_EYE);
}

void EnHonotrap_EyeIdle(EnHonotrap* self, PlayState* play) {
    if (self->actor.child != NULL) {
        self->timer = 300;
    } else if ((self->timer <= 0) && (self->actor.xzDistToPlayer < 750.0f)) {
        if ((self->actor.playerHeightRel < 0.0f) && (self->actor.playerHeightRel > -700.0f)) {
            s16 angle = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

            if ((angle > -0x4000) && (angle < 0x4000)) {
                EnHonotrap_SetupEyeOpen(self);
            }
        }
    }
}
#endif
static void EnHonotrap_SetupEyeAttack(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeAttack;
    self->eyeState = HONOTRAP_EYE_OPEN;
}

void EnHonotrap_EyeOpen(EnHonotrap* self, PlayState* play) {
    self->eyeState--;
    self->actor.colorFilterTimer = 60;
    if (self->eyeState <= HONOTRAP_EYE_OPEN) {
        EnHonotrap_SetupEyeAttack(self);
        Actor_SpawnAsChild(
            &play->actorCtx, &self->actor, play, ACTOR_EN_HONOTRAP,
            (Math_SinS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.x, self->actor.home.pos.y - 10.0f,
            (Math_CosS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.z, self->actor.home.rot.x,
            self->actor.home.rot.y, self->actor.home.rot.z, HONOTRAP_TYPE_FLAME_MOVE);
    }
}
#ifdef NON_MATCHING
// EnHonotrap_EyeIdle2 is 3 words off as EnHonotrap_EyeIdle is: yawTowardsPlayer and shape.rot.y load into r2 and r1 in
// the game. Its red filter and timer last 60 frames (40 in mm).
static void EnHonotrap_SetupEyeOpen2(EnHonotrap* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EV_RED_EYE);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 255, COLORFILTER_BUFFLAG_OPA, 60);
    self->timer = 60;
    self->actionFunc = EnHonotrap_EyeOpen2;
}

void EnHonotrap_EyeIdle2(EnHonotrap* self, PlayState* play) {
    if ((self->timer <= 0) && (self->actor.xzDistToPlayer < 120.0f)) {
        if ((self->actor.playerHeightRel < 0.0f) && (self->actor.playerHeightRel > -700.0f)) {
            s16 angle = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

            if ((angle > -0x4000) && (angle < 0x4000)) {
                EnHonotrap_SetupEyeOpen2(self);
            }
        }
    }
}
#endif

static void EnHonotrap_SetupEyeAttack2(EnHonotrap* self);

void EnHonotrap_EyeOpen2(EnHonotrap* self, PlayState* play) {
    s32 pad;

    self->eyeState--;
    self->actor.colorFilterTimer = 60;
    if (self->eyeState <= HONOTRAP_EYE_OPEN) {
        Actor_SpawnAsChild(
            &play->actorCtx, &self->actor, play, ACTOR_EN_HONOTRAP,
            (Math_SinS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.x, self->actor.home.pos.y,
            (Math_CosS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.z, self->actor.home.rot.x,
            self->actor.home.rot.y, self->actor.home.rot.z, HONOTRAP_TYPE_FLAME_GROUP);
        EnHonotrap_SetupEyeAttack2(self);
    }
}

static void EnHonotrap_SetupEyeAttack2(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeAttack2;
    self->eyeState = HONOTRAP_EYE_OPEN;
}

void EnHonotrap_EyeClose(EnHonotrap* self, PlayState* play) {
    self->eyeState++;
    if (self->eyeState >= HONOTRAP_EYE_SHUT) {
        EnHonotrap_SetupEyeIdle(self);
        self->timer = 300;
    }
}

static void EnHonotrap_FlameCollisionCheck(EnHonotrap* self, PlayState* play) {
    ColliderCylinder* collider = &self->collider.cyl;

    Collider_UpdateCylinder(&self->actor, collider);
    CollisionCheck_SetAT(play, &play->colChkCtx, &collider->base);
    CollisionCheck_SetAC(play, &play->colChkCtx, &collider->base);
    FUN_002130a4(play, &play->colChkCtx, &collider->base);
    self->colChkFlags |= HONOTRAP_AT_ACTIVE;
    self->colChkFlags |= HONOTRAP_AC_ACTIVE;
    self->colChkFlags |= HONOTRAP_OC_ACTIVE;
}

static void EnHonotrap_SetupFlameVanish(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_FlameVanish;
}

void EnHonotrap_FlameDrop(EnHonotrap* self, PlayState* play) {
    if ((self->collider.tris.base.atFlags & AT_HIT) || (self->timer <= 0)) {
        if ((self->collider.tris.base.atFlags & AT_HIT) && !(self->collider.tris.base.atFlags & AT_BOUNCED)) {
            func_800B8D98(play, &self->actor, 5.0f, self->actor.yawTowardsPlayer, 0.0f);
        }
        self->actor.velocity.z = 0.0f;
        self->actor.velocity.y = 0.0f;
        self->actor.velocity.x = 0.0f;
        EnHonotrap_SetupFlameVanish(self);
        return;
    }
    if (self->actor.velocity.y > 0.0f) {
        self->actor.world.pos.x += self->actor.velocity.x;
        self->actor.world.pos.z += self->actor.velocity.z;
        Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 12.0f, 0.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    }
    if (!Math_StepToF(&self->actor.world.pos.y, self->actor.floorHeight + 1.0f, self->actor.velocity.y)) {
        self->actor.velocity.y += 2.0f / 3.0f;
    } else {
        self->actor.velocity.y = 0.0f;
    }
    EnHonotrap_FlameCollisionCheck(self, play);
}

static void EnHonotrap_SetupFlameDrop(EnHonotrap* self) {
    self->timer = 60;
    self->actor.velocity.y = 1.0f;
    self->actor.velocity.x = 2.0f * Math_SinS(self->actor.world.rot.y);
    self->actor.velocity.z = 2.0f * Math_CosS(self->actor.world.rot.y);
    self->actionFunc = EnHonotrap_FlameDrop;
}

static void EnHonotrap_SetupFlameMove(EnHonotrap* self) {
    f32 distInverse;

    self->actionFunc = EnHonotrap_FlameMove;
    distInverse = 1.0f / (FUN_004f8534(&self->actor, &self->targetPos) + 1.0f);
    self->actor.velocity.x = (self->targetPos.x - self->actor.world.pos.x) * distInverse;
    self->actor.velocity.y = (self->targetPos.y - self->actor.world.pos.y) * distInverse;
    self->actor.velocity.z = (self->targetPos.z - self->actor.world.pos.z) * distInverse;
    self->speedMod = 0.0f;
    self->timer = 240;
}

void EnHonotrap_FlameGrow(EnHonotrap* self, PlayState* play) {
    f32 targetScale = (self->actor.params == HONOTRAP_TYPE_FLAME_MOVE) ? 0.004f : 0.0048f;
    s32 targetReached = Math_StepToF(&self->actor.scale.x, targetScale, 0.0006f);

    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    if (targetReached) {
        if (self->actor.params == HONOTRAP_TYPE_FLAME_MOVE) {
            EnHonotrap_SetupFlameMove(self);
        } else { // mm's HONOTRAP_TYPE_FLAME_DROP
            EnHonotrap_SetupFlameDrop(self);
        }
    }
}

static void EnHonotrap_SetupEyeClose(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeClose;
}

void EnHonotrap_EyeAttack(EnHonotrap* self, PlayState* play) {
    self->actor.colorFilterTimer = 60;
    if (self->timer <= 0) {
        EnHonotrap_SetupEyeClose(self);
        self->actor.colorFilterTimer = 0;
    }
}

static void EnHonotrap_SetupEyeClose2(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeClose2;
}

void EnHonotrap_EyeAttack2(EnHonotrap* self, PlayState* play) {
    self->actor.colorFilterTimer = 60;
    if (self->timer <= 0) {
        self->actor.colorFilterTimer = 0;
        EnHonotrap_SetupEyeClose2(self);
    }
}

void EnHonotrap_EyeClose2(EnHonotrap* self, PlayState* play) {
    self->eyeState++;
    if (self->eyeState >= HONOTRAP_EYE_SHUT) {
        EnHonotrap_SetupEyeIdle2(self);
    }
}

// mm's EnHonotrap_Destroy; MM3D also frees the eye's model and the flames' model pairs.
void EnHonotrap_Destroy(Actor* thisx, PlayState* play) {
    s16 params;
    EnHonotrap* self = (EnHonotrap*)thisx;
    s32 i;

    params = self->actor.params;
    if ((params == HONOTRAP_TYPE_EYE) || (params == HONOTRAP_TYPE_EYE_MUTI_FLAME)) {
        Collider_DestroyTris(play, &self->collider.tris);
        func_0048E654(&self->model);
    } else {
        Collider_DestroyCylinder(play, &self->collider.cyl);
        if (params == HONOTRAP_TYPE_FLAME_GROUP) {
            for (i = 0; i < 6; i++) {
                if (self->pairs[i] != NULL) {
                    FUN_005efcec(self->pairs[i]);
                    FUN_001dace8(D_0072F7F0, self->pairs[i]);
                    self->pairs[i] = NULL;
                }
            }
        } else if (self->pairs[0] != NULL) {
            FUN_005efcec(self->pairs[0]);
            FUN_001dace8(D_0072F7F0, self->pairs[0]);
            self->pairs[0] = NULL;
        }
    }
}
}
