/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ik/z_en_ik.c.
 * `this` is `self`; the animations are numbers.
 * EnIk_ReactToAttack has EnIk_SetupIdle inlined, which is external as in mm (symbols/removed.csv). MM3D's:
 * - invincibilityFrames is 18 (0x2779E8; mm's 12), and mm's colorFilterTimer is not set.
 * - EnIk_SetupIdle's timer is 15 (0x277A2C; mm's 10), both of its animations are number 4 (0x277A0C, 0x277A40; mm has
 *   two), and it stores the speed before the action, here (0x277A60) and where mm's EnIk_Init has it (0x2E0010).
 * FUN_003e6080 is mm's EnIk_PlayCutscene, with EnIk_SetupReactToAttack and EnIk_SetupDie inlined.
 * MM3D's: invincibilityFrames is 18 (0x3E6094; mm's 12), the die timer 36 (0x3E61B8; mm's 24),
 * CutsceneManager_IsNext and CutsceneManager_Queue take 0 and 1 (0x3E60A4, 0x3E61D8), and the sound
 * 0x1000741 is one more than mm's NA_SE_EN_IRONNACK_DEAD gives. */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

void EnIk_SetupIdle(EnIk* self) {
    f32 endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)4);

    if (self->drawArmorFlags != 0) {
        self->timer = 15;
    } else {
        self->timer = 0;
    }
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)4, 1.0f, endFrame, endFrame, ANIMMODE_ONCE, self->timer);
    self->actor.speed = 0.0f;
    self->actionFunc = FUN_0056b5e0;
}

static void EnIk_SetupReactToAttack(EnIk* self, s32 arg1) {
    s16 yawDiff;

    if (arg1) {
        func_800BE504(&self->actor, &self->colliderCylinder);
    }
    self->actor.speed = 6.0f;
    yawDiff = (self->actor.world.rot.y - self->actor.shape.rot.y) + 0x8000;
    if (ABS_ALT(yawDiff) <= 0x4000) {
        FUN_00515538(&self->skelAnime, (struct AnimationHeader*)8, -4.0f);
    } else {
        FUN_00515538(&self->skelAnime, (struct AnimationHeader*)5, -4.0f);
    }
    self->actionFunc = EnIk_ReactToAttack;
}

void EnIk_ReactToAttack(EnIk* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    if (self->subCamId != SUB_CAM_ID_DONE) {
        Play_SetCameraAtEye(play, self->subCamId, &self->actor.focus.pos, &Play_GetCamera(play, self->subCamId)->eye);
    }
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->subCamId != SUB_CAM_ID_DONE) {
            CutsceneManager_Stop(self->actor.csId);
            self->subCamId = SUB_CAM_ID_DONE;
            EnIk_SetupIdle(self);
        } else {
            EnIk_CheckActions(self, play);
        }
    } else {
        self->invincibilityFrames = 18;
    }
}

static void EnIk_SetupDie(EnIk* self) {
    self->actor.speed = 0.0f;
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)7, -4.0f);
    self->timer = 36;
    Actor_PlaySfx(&self->actor, 0x1000741);
    self->actionFunc = FUN_00553be0;
}

void FUN_003e6080(EnIk* self, PlayState* play) {
    Vec3f subCamEye;

    self->invincibilityFrames = 18;
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        if (self->actor.csId != CS_ID_NONE) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->actor.csId, &self->actor);
            self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
            subCamEye.x = self->actor.focus.pos.x + (Math_SinS(self->actor.shape.rot.y - 0x2000) * 120.0f);
            subCamEye.y = self->actor.focus.pos.y + 20.0f;
            subCamEye.z = self->actor.focus.pos.z + (Math_CosS(self->actor.shape.rot.y - 0x2000) * 120.0f);
            Play_SetCameraAtEye(play, self->subCamId, &self->actor.focus.pos, &subCamEye);
        }
        if (self->actor.colChkInfo.health != 0) {
            EnIk_SetupReactToAttack(self, false);
        } else {
            EnIk_SetupDie(self);
        }
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
