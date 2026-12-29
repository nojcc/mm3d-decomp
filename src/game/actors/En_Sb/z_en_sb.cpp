/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sb/z_en_sb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the animations
 * are indices (SB_ANIM_*) and Animation_GetLastFrame takes the skeleton (FUN_00240c08), and the Animation_Change
 * calls (FUN_0046bf8c) in EnSb_SetupOpen and EnSb_SetupBounce pass morphFrames -0.0f (mm's 0.0f). EnSb_SetupOpen and
 * EnSb_SetupBounce are static (MM3D inlines them). EnSb_SetupWaitClosed and EnSb_SetupLunge pass morphFrames -0.0f too
 * (mm's 0.0f and 0), and EnSb_SetupLunge is out of line but inlined in EnSb_TurnAround, as here; EnSb_SpawnBubbles is
 * static (MM3D inlines it). EnSb_Open, EnSb_WaitOpen and EnSb_Bounce are in z_en_sb_2.cpp.
 * FUN_002e7d5c is mm's EnSb_Destroy, the destroy slot of the profile at 0x682AC0; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2E7D78).
 * EnSb_Init is the init slot of the same profile; MM3D sets velocity.y before fireCount (0x2E7CBC) and unk_504 to -1
 * (0x2E7CD4). */
#include "game/actors/En_Sb/z_en_sb.h"

extern "C" {

extern InitChainEntry D_00682B68[];
extern struct DamageTable D_00682B18;
extern ColliderCylinderInitType1 D_00682AE0;

void FUN_002e7d5c(Actor* thisx, PlayState* play) {
    EnSb* self = (EnSb*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

static void EnSb_SetupOpen(EnSb* self) {
    FUN_0046bf8c(&self->skelAnime, SB_ANIM_OPEN, 1.0f, 0, FUN_00240c08(&self->skelAnime, SB_ANIM_OPEN), ANIMMODE_ONCE,
                 -0.0f);
    self->state = SHELLBLADE_OPEN;
    self->actionFunc = EnSb_Open;
    //! @bug Incorrect sfx (mm's note): OoT's NA_SE_EN_SHELL_MOUTH, which is NA_SE_EN_KUSAMUSHI_VIBE in MM
    Actor_PlaySfx(&self->actor, NA_SE_EN_KUSAMUSHI_VIBE);
}

static void EnSb_SetupBounce(EnSb* self) {
    FUN_0046bf8c(&self->skelAnime, SB_ANIM_BOUNCE, 1.0f, 0, FUN_00240c08(&self->skelAnime, SB_ANIM_BOUNCE),
                 ANIMMODE_ONCE, -0.0f);
    self->state = SHELLBLADE_BOUNCE;
    self->actionFunc = EnSb_Bounce;
}

void EnSb_Idle(EnSb* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x7D0, 0);
    if ((self->actor.xzDistToPlayer <= 240.0f) && (self->actor.xzDistToPlayer > 0.0f)) {
        EnSb_SetupOpen(self);
    }
}

void EnSb_Lunge(EnSb* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.2f);
    if ((self->actor.velocity.y <= -0.1f) || (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH)) {
        if (!(self->actor.depthInWater > 0.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
        }
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND_TOUCH;
        EnSb_SetupBounce(self);
    }
}

static void EnSb_SpawnBubbles(PlayState* play, EnSb* self) {
    s32 bubbleCount;

    if (self->actor.depthInWater > 0.0f) {
        for (bubbleCount = 0; bubbleCount < 10; bubbleCount++) {
            EffectSsBubble_Spawn(play, &self->actor.world.pos, 10.0f, 10.0f, 30.0f, 0.25f);
        }
    }
}

void EnSb_SetupWaitClosed(EnSb* self) {
    FUN_0046bf8c(&self->skelAnime, SB_ANIM_WAIT_CLOSED, 1.0f, 0, FUN_00240c08(&self->skelAnime, SB_ANIM_WAIT_CLOSED),
                 ANIMMODE_ONCE, -0.0f);
    self->state = SHELLBLADE_WAIT_CLOSED;
    self->actionFunc = EnSb_Idle;
}

void EnSb_SetupLunge(EnSb* self) {
    f32 endFrame = FUN_00240c08(&self->skelAnime, SB_ANIM_LUNGE);
    f32 playbackSpeed = self->actor.depthInWater > 0.0f ? 1.0f : 0.0f;

    FUN_0046bf8c(&self->skelAnime, SB_ANIM_LUNGE, playbackSpeed, 0.0f, endFrame, ANIMMODE_ONCE, -0.0f);
    self->state = SHELLBLADE_LUNGE;
    self->actionFunc = EnSb_Lunge;
    //! @bug Incorrect sfx (mm's note), as in EnSb_SetupOpen
    Actor_PlaySfx(&self->actor, NA_SE_EN_KUSAMUSHI_VIBE);
}

void EnSb_TurnAround(EnSb* self, PlayState* play) {
    s16 invertedYaw = BINANG_ROT180(self->yawAngle);

    Math_SmoothStepToS(&self->actor.shape.rot.y, invertedYaw, 1, 0x1F40, 0xA);
    if (self->actor.shape.rot.y == invertedYaw) {
        self->actor.world.rot.y = self->yawAngle;
        if (self->actor.depthInWater > 0.0f) {
            self->actor.velocity.y = 3.0f;
            self->actor.speed = 5.0f;
            self->actor.gravity = -0.35f;
        } else {
            self->actor.velocity.y = 2.0f;
            self->actor.speed = 6.0f;
            self->actor.gravity = -2.0f;
        }
        EnSb_SpawnBubbles(play, self);
        self->bounceCounter = 3;
        EnSb_SetupLunge(self);
    }
}

#ifdef NON_MATCHING
// 24 words off: the registers of the first stores (0x2E7BBC) and the order of a call's arguments (0x2E7C1C).
void EnSb_Init(Actor* thisx, PlayState* play) {
    EnSb* self = (EnSb*)thisx;

    Actor_ProcessInitChain(&self->actor, D_00682B68);
    self->actor.colChkInfo.damageTable = &D_00682B18;
    self->actor.colChkInfo.mass = 10;
    self->actor.colChkInfo.health = 2;
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 SB_ANIM_OPEN, self->jointTable, self->morphTable, OBJECT_SB_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinderType1(play, &self->collider, &self->actor, &D_00682AE0);
    self->isDead = false;
    self->actor.colChkInfo.mass = 90;
    self->actor.shape.rot.y = 0;
    self->actor.speed = 0.0f;
    self->actor.gravity = -0.35f;
    self->actor.velocity.y = -1.0f;
    self->fireCount = 0;
    self->unk_4FE = 0;
    self->unk_504 = -1;
    Actor_SetScale(&self->actor, 0.006f);
    EnSb_SetupWaitClosed(self);
}
#endif
}
