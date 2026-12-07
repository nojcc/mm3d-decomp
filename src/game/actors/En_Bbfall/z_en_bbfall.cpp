/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnBbfall_SetupEmerge and
 * EnBbfall_EnableColliders are static: MM3D inlines them. EnBbfall_SetupEmerge sets the upward velocity right after the
 * gravity, where mm sets it after the collider flags. EnBbfall_PlaySfx and EnBbfall_SetupFly are static too (MM3D
 * inlines them), and EnBbfall_PlaySfx's Animation_OnFrame is FUN_004cfac0(skel, frame, 2/3). EnBbfall_SinkIntoLava
 * sets the timer to 15 where mm's is 10 (20 fps to 30 fps) and calls EnBbfall_SetupWaitForPlayer out of line.
 * EnBbfall_Fly steps the flame's width to 0.8 (mm's 1.0), and on a bounce turns toward its home when the player is
 * 500 units away or more (MM3D's own test) or else by a random step scaled to 30 frames a second (STEP_30FPS);
 * EnBbfall_CheckForWall, EnBbfall_IsTouchingLava and EnBbfall_SetupSinkIntoLava are static (MM3D inlines them). */
#include "game/actors/En_Bbfall/z_en_bbfall.h"

extern "C" {

static void EnBbfall_EnableColliders(EnBbfall* self) {
    self->collider.elements[0].base.atDmgInfo.effect = ELEM_MATERIAL_UNK1; // Fire
    self->collider.elements[1].base.atElemFlags |= ATELEM_ON;
    self->collider.elements[2].base.atElemFlags |= ATELEM_ON;
}

static void EnBbfall_SetupEmerge(EnBbfall* self) {
    self->actor.gravity = -1.0f;
    self->actor.velocity.y = 17.0f;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->collider.base.atFlags |= AT_ON;
    self->collider.base.acFlags |= AC_ON;
    self->collider.base.ocFlags1 |= OC1_ON;
    EnBbfall_EnableColliders(self);
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLEFALL_APPEAR);
    self->actionFunc = EnBbfall_Emerge;
}

void EnBbfall_WaitForPlayer(EnBbfall* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    } else if ((Player_GetMask(play) != PLAYER_MASK_STONE) && (self->actor.xyzDistToPlayerSq <= SQ(250.0f))) {
        EnBbfall_SetupEmerge(self);
    }
}

static void EnBbfall_PlaySfx(EnBbfall* self) {
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_MOUTH);
    }

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_BUBLEFALL_FIRE);
}

#ifdef NON_MATCHING
// 11 words off.
static void EnBbfall_SetupFly(EnBbfall* self) {
    self->flameOpacity = 255;
    self->isBgCheckCollisionEnabled = true;
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.speed = 5.0f;
    self->actor.gravity = -1.0f;
    self->actionFunc = EnBbfall_Fly;
}

void EnBbfall_Emerge(EnBbfall* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (self->actor.home.pos.y < self->actor.world.pos.y) {
        EnBbfall_SetupFly(self);
    }

    EnBbfall_PlaySfx(self);
}
#endif

void EnBbfall_SinkIntoLava(EnBbfall* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (self->actor.world.pos.y < (self->actor.floorHeight - 90.0f)) {
        self->timer = 15;
        EnBbfall_SetupWaitForPlayer(self);
    } else {
        EnBbfall_PlaySfx(self);
    }
}

static void EnBbfall_CheckForWall(EnBbfall* self) {
    s16 yawDiff;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        yawDiff = self->actor.shape.rot.y - self->actor.wallYaw;

        if (ABS_ALT(yawDiff) > 0x4000) {
            self->actor.shape.rot.y = ((self->actor.wallYaw * 2) - self->actor.shape.rot.y) - 0x8000;
        }

        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WALL;
    }
}

static s32 EnBbfall_IsTouchingLava(EnBbfall* self, PlayState* play) {
    if (!SurfaceType_IsWallDamage(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId)) {
        s32 floorType = SurfaceType_GetFloorType(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);

        if ((floorType == FLOOR_TYPE_2) || (floorType == FLOOR_TYPE_3) || (floorType == FLOOR_TYPE_9)) {
            return true;
        }
    }

    return false;
}

static void EnBbfall_SetupSinkIntoLava(EnBbfall* self) {
    self->isBgCheckCollisionEnabled = false;
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = EnBbfall_SinkIntoLava;
}

void EnBbfall_Fly(EnBbfall* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->flameScaleY, 0.8f, 0.1f);
    Math_StepToF(&self->flameScaleX, 0.8f, 0.1f);
    EnBbfall_CheckForWall(self);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (EnBbfall_IsTouchingLava(self, play)) {
            EnBbfall_SetupSinkIntoLava(self);
        } else {
            self->actor.velocity.y *= -1.2f;
            self->actor.velocity.y = CLAMP(self->actor.velocity.y, 8.0f, 12.0f);
            if (self->actor.xyzDistToPlayerSq >= SQ(500.0f)) {
                self->actor.shape.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.home.pos);
            } else {
                self->actor.shape.rot.y += (s16)STEP_30FPS(Rand_CenteredFloat(0x12000));
            }
        }

        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    EnBbfall_PlaySfx(self);
}
}
