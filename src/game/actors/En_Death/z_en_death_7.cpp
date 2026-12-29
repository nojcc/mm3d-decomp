/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Death/z_en_death.c.
 * EnDeath_IntroCutscenePart3, with EnDeath_SetupIntroCutscenePart4 inlined. `this` is `self`. MM3D's: the part ends
 * with the animation, not the scale, he does not turn, and part 4 starts animation 7,
 * times the camera by its length less 15 (0x2C7B74) and does not set actionTimer (mm's 10). CopyF32 copies a float
 * where the game loads and stores it through a core register. */
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

#ifdef NON_MATCHING
// About 26 words off: the game loads a 1 for unk_89 alone (0x2C7B80).
static void EnDeath_SetupIntroCutscenePart4(EnDeath* self, PlayState* play) {
    Camera* camera = Play_GetCamera(play, self->camId);
    f32 invAnimDuration = 1.0f / (FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)7) - 15);

    self->skelAnime.unk_89 = true;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)7, 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)7), ANIMMODE_ONCE, 0.0f);
    self->actor.shape.rot.y = self->actor.home.rot.y;
    self->camEyeTarget.x = Math_SinS(self->actor.home.rot.y) * 50.0f + self->actor.world.pos.x;
    self->camEyeTarget.z = Math_CosS(self->actor.home.rot.y) * 50.0f + self->actor.world.pos.z;
    self->camEyeTarget.y = self->actor.home.pos.y + 95.0f;
    CopyF32(&self->camAtTarget.x, &self->actor.world.pos.x);
    CopyF32(&self->camAtTarget.z, &self->actor.world.pos.z);
    self->camAtTarget.y = self->actor.world.pos.y + 100.0f;
    self->camEyeSpeed = Math_Vec3f_DistXYZ(&camera->eye, &self->camEyeTarget) * invAnimDuration;
    self->camAtSpeed = Math_Vec3f_DistXYZ(&camera->at, &self->camAtTarget) * invAnimDuration;

    self->actionFunc = EnDeath_IntroCutscenePart4;
}

void EnDeath_IntroCutscenePart3(EnDeath* self, PlayState* play) {
    s32 animDone;

    Math_StepToF(&self->actor.scale.x, 0.01f, 0.0005f);
    animDone = FUN_004cfab0(&self->skelAnime);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    if (animDone) {
        self->inEarlyIntro = false;
        EnDeath_SetupIntroCutscenePart4(self, play);
    }
    EnDeath_UpdateCoreVelocityAndRotation(self);
}
#endif
}
