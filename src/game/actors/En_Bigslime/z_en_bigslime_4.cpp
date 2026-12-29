/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.c.
 * EnBigslime_UpdateCameraGrabPlayer, unchanged, with `this` renamed `self`. Its three callers (0x24DFE8, 0x255F08 and
 * 0x273880) are mm's three. */
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

void EnBigslime_UpdateCameraGrabPlayer(EnBigslime* self, PlayState* play) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);
    Vec3f subCamEye;
    Vec3f subCamAt;

    Math_Vec3f_Copy(&subCamEye, &subCam->eye);
    Math_Vec3f_Copy(&subCamAt, &subCam->at);

    Math_StepToF(&subCamEye.x, (Math_SinS(self->subCamYawGrabPlayer) * 250.0f) + self->actor.world.pos.x, 10.0f);
    Math_StepToF(&subCamEye.y, GBT_ROOM_5_MIN_Y + 187.5f, 10.0f);
    Math_StepToF(&subCamEye.z, (Math_CosS(self->subCamYawGrabPlayer) * 250.0f) + self->actor.world.pos.z, 10.0f);

    Math_StepToF(&subCamAt.x, self->actor.world.pos.x, 10.0f);
    Math_StepToF(&subCamAt.y, GBT_ROOM_5_MIN_Y + 87.5f, 10.0f);
    Math_StepToF(&subCamAt.z, self->actor.world.pos.z, 10.0f);

    Play_SetCameraAtEye(play, self->subCamId, &subCamAt, &subCamEye);
}
}
