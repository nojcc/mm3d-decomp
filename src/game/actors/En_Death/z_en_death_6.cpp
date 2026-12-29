/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Death/z_en_death.c.
 * EnDeath_IntroCutscenePart4. `this` is `self`; the next part is FUN_003800e0. EnDeath_SetupIntroCutscenePart5 is
 * inlined; it clears skelAnime.unk_89 and changes to animation 9 through FUN_0050f550. MM3D does not wait for an action
 * timer once the animation ends. The voice plays at the Vec3f at 0x960C (0x33D4BC), which has the place of mm's
 * scytheWorldPos; mm passes scytheScreenPos. FUN_0043f6b4 takes play as well. */
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

static void EnDeath_SetupIntroCutscenePart5(EnDeath* self, PlayState* play) {
    Camera* camera = Play_GetCamera(play, self->camId);

    SkelAnime_SetUnk89(&self->skelAnime, 0);
    FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)9);
    self->matAnimStep = 23;
    FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
    self->camEyeTarget.x = Math_SinS(self->actor.home.rot.y) * 230.0f + self->actor.world.pos.x;
    self->camEyeTarget.z = Math_CosS(self->actor.home.rot.y) * 230.0f + self->actor.world.pos.z;
    self->camEyeTarget.y = self->actor.home.pos.y + 40.0f;
    self->camAtTarget.y = self->actor.world.pos.y + 85.0f;
    self->camEyeSpeed = Math_Vec3f_DistXYZ(&camera->eye, &self->camEyeTarget) * (1.0f / 7.0f);
    self->camAtSpeed = Math_Vec3f_DistXYZ(&camera->at, &self->camAtTarget) * (1.0f / 7.0f);
    Audio_PlaySfx_AtPos(&self->scytheWorldPos, NA_SE_EN_DEATH_VOICE);
    self->actionFunc = FUN_003800e0;
}

void EnDeath_IntroCutscenePart4(EnDeath* self, PlayState* play) {
    Camera* camera = Play_GetCamera(play, self->camId);

    if (self->matAnimStep < 23) {
        self->matAnimStep++;
    }
    Math_Vec3f_StepTo(&camera->eye, &self->camEyeTarget, self->camEyeSpeed);
    Math_Vec3f_StepTo(&camera->at, &self->camAtTarget, self->camAtSpeed);
    Play_SetCameraAtEye(play, self->camId, &camera->at, &camera->eye);
    if (FUN_004cfab0(&self->skelAnime)) {
        EnDeath_SetupIntroCutscenePart5(self, play);
    }
    EnDeath_UpdateCoreVelocityAndRotation(self);
}
}
