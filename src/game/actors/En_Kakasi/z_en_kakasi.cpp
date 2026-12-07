/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Kakasi/z_en_kakasi.h"

extern "C" {

void func_8096FAAC(EnKakasi* self, PlayState* play) {
    if (self->subCamId != SUB_CAM_ID_DONE) {
        Math_ApproachF(&self->subCamEye.x, self->subCamEyeNext.x, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamEye.y, self->subCamEyeNext.y, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamEye.z, self->subCamEyeNext.z, 0.4f, 4.0f);

        Math_ApproachF(&self->subCamAt.x, self->subCamAtNext.x, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamAt.y, self->subCamAtNext.y, 0.4f, 4.0f);
        Math_ApproachF(&self->subCamAt.z, self->subCamAtNext.z, 0.4f, 4.0f);

        Math_ApproachF(&self->subCamFov, self->subCamFovNext, 0.3f, 10.0f);

        Play_SetCameraAtEye(play, self->subCamId, &self->subCamAt, &self->subCamEye);
        Play_SetCameraFov(play, self->subCamId, self->subCamFov);
    }
}
}
