/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minideath/z_en_minideath.c. Function bodies as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and EnMinideath_Scatter's heights, read in place where mm copies them to the locals y and
 * parentY (with the locals the two compares take their operands the other way round). EnMinideath_UpdateCrowdState
 * and EnMinideath_SetupIntro3 are static: MM3D inlines them into EnMinideath_Intro2. EnMinideath_SwarmFollower splits
 * the bats at number 7 (mm 10) and counts the swarm's hits in PlayState's unk_CE34 (mm's file-level sNumSwarmHits).
 * EnMinideath_Intro1 places bats 5 and 10 (mm 6 and 12) and multiplies coreVelocity by the sine and cosine (mm the
 * other way round); EnMinideath_SetupIntro2 is static: MM3D inlines it.
 * FUN_0045be88 is mm's EnMinideath_Destroy, by the destroy slot of the actor's profile (named FUN_: other functions
 * share its code shape). */
#include "game/actors/En_Minideath/z_en_minideath.h"
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

void EnMinideath_CrowdParent(EnMinideath* self, PlayState* play) {
    s16 yaw = self->spawnShapeYaw + self->actor.parent->shape.rot.y;

    self->actor.world.pos.x = self->actor.parent->world.pos.x + Math_SinS(yaw) * 60.0f;
    self->actor.world.pos.z = self->actor.parent->world.pos.z + Math_CosS(yaw) * 60.0f;
    self->actor.world.pos.y = self->actor.parent->world.pos.y + self->initialHeightDiffFromParent;
    self->actor.shape.rot.y = self->actor.parent->shape.rot.y;
}

void EnMinideath_Dead(EnMinideath* self, PlayState* play) {
    if (self->actor.parent->update == NULL) {
        Actor_Kill(&self->actor);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
    }
}

static void EnMinideath_SetupReturn(EnMinideath* self) {
    self->actor.params = MINIDEATH_ACTION_CONTINUE;
    self->actionFunc = EnMinideath_Return;
}

void EnMinideath_Scatter(EnMinideath* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 6.0f, 0.5f);

    if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->moveDirection.y, 0x480) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
        // Fly away from walls
        self->moveDirection.y = ((s32)Rand_Next() >> 18) + self->actor.wallYaw;
    }

    if (Math_ScaledStepToS(&self->actor.shape.rot.x, self->moveDirection.x, 0x480)) {
        if (self->actor.world.pos.y < self->actor.parent->home.pos.y + 50.0f) {
            self->moveDirection.x = -0x800 - (Rand_Next() >> 20);
        } else if (self->actor.world.pos.y > self->actor.parent->home.pos.y + 200.0f) {
            self->moveDirection.x = 0x800 + (Rand_Next() >> 20);
        }
    }

    if (self->timer == 0) {
        EnMinideath_SetupReturn(self);
    } else {
        self->timer--;
    }
}
static void EnMinideath_UpdateCrowdState(EnMinideath* self, s32 crowdParent) {
    // If the state is changed to the same as before, don't update the count
    if (self->crowdState != crowdParent) {
        self->crowdState = crowdParent;

        // Gomess params stores the number of crowding bats
        if (crowdParent == true) {
            self->actor.parent->params++;
        } else {
            self->actor.parent->params--;
        }
    }
}

static void EnMinideath_SetupIntro3(EnMinideath* self) {
    s32 i;

    self->actor.speed = 0.0f;
    EnMinideath_UpdateCrowdState(self, true);

    for (i = 0; i < MINIDEATH_NUM_EFFECTS; i++) {
        self->effects[i].timer = 0;
    }
    self->actionFunc = EnMinideath_Intro3;
}

#ifdef NON_MATCHING
// 8 words off: the game loads EnMinideath_SwarmFollower's own address from the literal pool, armcc makes it from the pc
// (sub r2, pc, #180), so the pool is a word short. Grezzo: the bats' halves split at number 7 (mm 10).
void EnMinideath_SwarmFollower(EnMinideath* self, PlayState* play) {
    Vec3f targetFocus;
    s16 yawOffset = 0;

    Math_StepToF(&self->actor.speed, 6.0f, 0.2f);
    if (self->timer > 0) {
        self->timer--;
    }

    if (self->targetActor->id != ACTOR_EN_MINIDEATH) {
        if (self->timer == 0) {
            self->targetActor = self->actor.parent;
        }
        Math_Vec3f_Copy(&targetFocus, &self->targetActor->focus.pos);
        if (FUN_004f8534(&self->actor, &targetFocus) > 200.0f) {
            if (self->number < 7) {
                yawOffset = -0x1C00;
            } else {
                yawOffset = 0x1C00;
            }
            targetFocus.y += 50.0f;
        }
    } else {
        if (((EnMinideath*)self->targetActor)->actionFunc != EnMinideath_SwarmFollower) {
            Math_Vec3f_Copy(&targetFocus, &self->actor.parent->focus.pos);
        } else {
            Math_Vec3f_Copy(&targetFocus, &self->targetActor->focus.pos);
        }
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &targetFocus) + yawOffset, 5, 0xC00, 0x80);
    Math_SmoothStepToS(&self->actor.shape.rot.x, FUN_004e81bc(&self->actor, &targetFocus), 5, 0xC00, 0x80);
    if ((self->collider.base.atFlags & AT_HIT) && self->timer > 0) {
        play->unk_CE34++;
    }
    if (self->timer == 0 && FUN_004f8534(&self->actor, &self->actor.parent->focus.pos) < 50.0f) {
        EnMinideath_SetupIntro3(self);
    }
}
#endif

void EnMinideath_Intro2(EnMinideath* self, PlayState* play) {
    FUN_004f8534(&self->actor, &self->actor.parent->focus.pos);
    Math_ScaledStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &self->actor.parent->focus.pos), 0x800);
    Math_ScaledStepToS(&self->actor.shape.rot.x, FUN_004e81bc(&self->actor, &self->actor.parent->focus.pos), 0x800);
    if (self->actor.params == MINIDEATH_ACTION_INTRO_3) {
        self->collider.base.atFlags |= AT_ON;
        EnMinideath_SetupIntro3(self);
    }
}

static void EnMinideath_SetupIntro2(EnMinideath* self) {
    self->actor.params = MINIDEATH_ACTION_CONTINUE;
    self->actionFunc = EnMinideath_Intro2;
    self->actor.speed = 5.0f;
}

void EnMinideath_Intro1(EnMinideath* self, PlayState* play) {
    EnDeath* parent;
    Vec3f sp38;
    s32 phi_v0;
    s16 angle;

    Math_StepToF(&self->actor.speed, 15.0f, 0.5f);

    if (self->actor.child == NULL) {
        phi_v0 = 0;
        angle = 0;
    } else if (self->number == 5) {
        phi_v0 = 1;
        angle = 0x5555;
    } else if (self->number == 10) {
        phi_v0 = 2;
        angle = -0x5556;
    } else {
        phi_v0 = -1;
        Math_Vec3f_Copy(&sp38, &self->actor.child->world.pos);
        angle = 0;
    }

    if (phi_v0 != -1) {
        parent = (EnDeath*)self->actor.parent;

        angle += parent->coreRotation;
        sp38.x = self->actor.parent->world.pos.x + parent->coreVelocity * Math_SinS(angle);
        sp38.z = self->actor.parent->world.pos.z + parent->coreVelocity * Math_CosS(angle);
        sp38.y = self->actor.parent->world.pos.y + phi_v0 * 20;
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &sp38), 2, 0x1000, 0x100);
    if (self->actor.parent->scale.z > 0.0f) {
        sp38.y = self->actor.parent->world.pos.y + self->initialHeightDiffFromParent;
    }
    Math_SmoothStepToS(&self->actor.shape.rot.x, FUN_004e81bc(&self->actor, &sp38), 2, 0x1000, 0x100);
    if (self->actor.params == MINIDEATH_ACTION_INTRO_2) {
        EnMinideath_SetupIntro2(self);
    }
}

#ifdef NON_MATCHING
// 4 words off: the game compares y with parentY + 50.0f and parentY + 200.0f the other way round (VCMPE operands).
void EnMinideath_Death1(EnMinideath* self, PlayState* play) {
    f32 y;
    f32 parentY;

    Math_StepToF(&self->actor.speed, 5.0f, 0.2f);
    if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->moveDirection.y, 0x480) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
        // Fly away from walls
        self->moveDirection.y = ((s32)Rand_Next() >> 18) + self->actor.wallYaw;
    }

    if (Math_ScaledStepToS(&self->actor.shape.rot.x, self->moveDirection.x, 0x480)) {
        y = self->actor.world.pos.y;
        parentY = self->actor.parent->home.pos.y;
        if (y < parentY + 50.0f) {
            self->moveDirection.x = -0x800 - (Rand_Next() >> 20);
        } else if (y > parentY + 200.0f) {
            self->moveDirection.x = 0x800 + (Rand_Next() >> 20);
        }
    }
}
#endif

static void EnMinideath_SetupDead(EnMinideath* self) {
    self->actionFunc = EnMinideath_Dead;
}

void EnMinideath_Die(EnMinideath* self, PlayState* play) {
    MiniDeathEffect* effect;
    s32 i;
    s32 stepsComplete = 0;

    Math_StepToF(&self->actor.speed, 0.0f, 0.2f);
    Math_ScaledStepToS(&self->actor.shape.rot.x, self->moveDirection.x, 0x480);
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.speed = 0.0f;

        for (effect = self->effects, i = 0; i < MINIDEATH_NUM_EFFECTS; i++, effect++) {
            if (Math_StepToF(&effect->vel.y, 0.0f, 7.0f)) {
                stepsComplete++;
            }
        }
        if (stepsComplete == MINIDEATH_NUM_EFFECTS) {
            EnMinideath_SetupDead(self);
        }
    }
}

#ifdef NON_MATCHING
// EnMinideath_SwarmLeader, with EnMinideath_SetupCrowdParent inlined: 5 words off, from the target's y, which the
// game copies through r0 after loading the step's 5.0f where this goes through s0. MM3D sets the speed first.
static void EnMinideath_SetupCrowdParent(EnMinideath* self) {
    self->actor.speed = 0.0f;
    self->actor.shape.rot.x = 0;
    self->actionFunc = EnMinideath_CrowdParent;
}

void EnMinideath_SwarmLeader(EnMinideath* self, PlayState* play) {
    Vec3f target;

    if (self->timer > 0) {
        self->timer--;
    }
    target.x = (Math_SinS(self->actor.parent->shape.rot.y) * 20.0f) + self->actor.parent->focus.pos.x;
    target.z = (Math_CosS(self->actor.parent->shape.rot.y) * 20.0f) + self->actor.parent->focus.pos.z;
    target.y = self->actor.parent->focus.pos.y;
    Math_Vec3f_StepTo(&self->actor.world.pos, &target, 5.0f);
    if (self->timer == 0 && ((EnMinideath*)self->actor.child)->actionFunc != EnMinideath_SwarmFollower) {
        EnMinideath_SetupCrowdParent(self);
    }
}
#endif

void FUN_0045be88(Actor* thisx, PlayState* play) {
    EnMinideath* self = (EnMinideath*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
}
}
