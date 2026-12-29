/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso2/z_en_jso2.c: EnJso2_UpdateSubCam.
 * `this` is `self`. */
#include "game/actors/En_Jso2/z_en_jso2.h"

extern "C" {

void EnJso2_UpdateSubCam(EnJso2* self, PlayState* play) {
    if (self->subCamId != SUB_CAM_ID_DONE) {
        Math_ApproachF(&self->subCamEye.x, self->subCamEyeNext.x, self->subCamMaxVelocityFrac, self->subCamVelocity);
        Math_ApproachF(&self->subCamEye.y, self->subCamEyeNext.y, self->subCamMaxVelocityFrac, self->subCamVelocity);
        Math_ApproachF(&self->subCamEye.z, self->subCamEyeNext.z, self->subCamMaxVelocityFrac, self->subCamVelocity);
        Math_ApproachF(&self->subCamAt.x, self->subCamAtNext.x, self->subCamMaxVelocityFrac, self->subCamVelocity);
        Math_ApproachF(&self->subCamAt.y, self->subCamAtNext.y, self->subCamMaxVelocityFrac, self->subCamVelocity);
        Math_ApproachF(&self->subCamAt.z, self->subCamAtNext.z, self->subCamMaxVelocityFrac, self->subCamVelocity);
        Math_ApproachF(&self->subCamFov, self->subCamFovNext, 0.3f, 10.0f);
        Play_SetCameraAtEye(play, self->subCamId, &self->subCamAt, &self->subCamEye);
        Play_SetCameraFov(play, self->subCamId, self->subCamFov);
    }
}
}
