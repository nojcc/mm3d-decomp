/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * EnDinofos_IntroCutsceneBeforeFall, in its own unit so the one-caller statics in z_en_dinofos.cpp
 * stay inlined. The fall setup is inlined here. Gravity stays -2, and the eye offset stays 86 and 6. */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

static void EnDinofos_SetupIntroCutsceneFall(EnDinofos* self) {
    self->actor.gravity = -2.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_CRY);
    self->subCamEye.x = (Math_SinS(self->actor.shape.rot.y - 0xE00) * 86.0f) + self->actor.world.pos.x;
    self->subCamEye.y = self->actor.floorHeight + 6.0f;
    self->subCamEye.z = (Math_CosS(self->actor.shape.rot.y - 0xE00) * 86.0f) + self->actor.world.pos.z;
    self->cutsceneTimer = 0;
    self->actionFunc = EnDinofos_IntroCutsceneFall;
}

void EnDinofos_IntroCutsceneBeforeFall(EnDinofos* self, PlayState* play) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);

    self->cutsceneTimer--;
    Math_Vec3f_StepTo(&subCam->eye, &self->subCamEye, self->subCamEyeStep);
    Math_Vec3f_StepTo(&subCam->at, &self->subCamAt, self->subCamAtStep);
    Play_SetCameraAtEye(play, self->subCamId, &subCam->at, &subCam->eye);

    if (self->cutsceneTimer == 0) {
        EnDinofos_SetupIntroCutsceneFall(self);
    }
}
}
