/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Kin2_Fence/z_bg_kin2_fence.c. Function bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d.
 * FUN_004b47b0 is mm's BgKin2Fence_Update, unchanged. */
#include "game/actors/Bg_Kin2_Fence/z_bg_kin2_fence.h"

extern "C" {

static void BgKin2Fence_SetupDoNothing(BgKin2Fence* self) {
    self->actionFunc = BgKin2Fence_DoNothing;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 58.0f;
}

void BgKin2Fence_RaiseFence(BgKin2Fence* self, PlayState* play) {
    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + 58.0f, 5.0f)) {
        BgKin2Fence_SetupDoNothing(self);
    }
}

static void BgKin2Fence_SetupRaiseFence(BgKin2Fence* self) {
    self->actionFunc = BgKin2Fence_RaiseFence;
}

void BgKin2Fence_WaitBeforeOpen(BgKin2Fence* self, PlayState* play) {
    if (self->waitBeforeOpenTimer > 0) {
        self->waitBeforeOpenTimer -= 1;
    } else {
        BgKin2Fence_SetupRaiseFence(self);
    }
}

#define BG_KIN2_FENCE_GET_SWITCH_FLAG(actor) ((actor)->params & 0x7F)

// The wait is 14 frames scaled by 3/2.
static void BgKin2Fence_SetupWaitBeforeOpen(BgKin2Fence* self) {
    self->waitBeforeOpenTimer = 14 * 3 / 2;
    self->actionFunc = BgKin2Fence_WaitBeforeOpen;
}

// IsNext takes 0 and Queue takes 1.
void BgKin2Fence_PlayOpenCutscene(BgKin2Fence* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        Flags_SetSwitch(play, BG_KIN2_FENCE_GET_SWITCH_FLAG(&self->dyna.actor));
        BgKin2Fence_SetupWaitBeforeOpen(self);
        return;
    }
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
}

#ifdef NON_MATCHING
// BgKin2Fence_HandleMaskCode, with CheckHitMask, SpawnEyeSparkles and SetupPlayOpenCutscene inlined: 29 words off. The
// game reaches the colours (sPrimColor and sEnvColor, function statics) as sEyeSparkleSpawnPositions - 24 and - 20,
// one literal, which needs the unit's .data from C; with externs the registers then shift. MM3D's cooldown is 8 frames
// (mm 5).
static s32 BgKin2Fence_CheckHitMask(BgKin2Fence* self) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->colliderElements); i++) {
        if (self->collider.elements[i].base.acElemFlags & ACELEM_HIT) {
            return i;
        }
    }
    return -1;
}

static void BgKin2Fence_SpawnEyeSparkles(BgKin2Fence* self, PlayState* play, s32 mask) {
    s32 i;
    Vec3f sp58;
    MtxF mtx;

    FUN_001f0738(&mtx, self->dyna.actor.world.pos, &self->dyna.actor.shape.rot);

    for (i = 0; i < 2; i++) {
        FUN_00224540(&sp58, &mtx, &sEyeSparkleSpawnPositions[mask][i]);
        EffectSsKirakira_SpawnDispersed(play, &sp58, &gZeroVec3f, &gZeroVec3f, &D_80B6E870, &D_80B6E874, 6000, -10);
    }
}

static void BgKin2Fence_SetupPlayOpenCutscene(BgKin2Fence* self) {
    self->actionFunc = BgKin2Fence_PlayOpenCutscene;
}

void BgKin2Fence_HandleMaskCode(BgKin2Fence* self, PlayState* play) {
    s32 hitMask;
    s32 nextMask;

    if (self->collider.base.acFlags & AC_HIT) {
        hitMask = BgKin2Fence_CheckHitMask(self);
        if (hitMask >= 0) {
            nextMask = (s8)gCommonData.save.spiderHouseMaskOrder[self->masksHit];
            if (hitMask == nextMask) {
                Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
                self->masksHit += 1;
                BgKin2Fence_SpawnEyeSparkles(self, play, nextMask);
            } else {
                Audio_PlaySfx(NA_SE_SY_ERROR);
                self->masksHit = 0;
            }
        }
        self->collider.base.acFlags &= ~AC_HIT;
        self->cooldownTimer = 8;
        if (self->masksHit > 5) {
            BgKin2Fence_SetupPlayOpenCutscene(self);
            return;
        }
    } else {
        if (self->cooldownTimer > 0) {
            self->cooldownTimer -= 1;
            return;
        }
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

void FUN_004b47b0(Actor* thisx, PlayState* play) {
    BgKin2Fence* self = (BgKin2Fence*)thisx;

    self->actionFunc(self, play);
}
}
