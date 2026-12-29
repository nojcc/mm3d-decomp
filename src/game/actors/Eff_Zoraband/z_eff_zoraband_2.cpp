/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Eff_Zoraband/z_eff_zoraband.c.
 * EffZoraband_Draw. `this` is `self`. MM3D draws two models, the second at the alpha, where mm draws display lists.
 * FUN_001fe8a0 copies the matrix, which Mtx_RotateYSInline turns to the camera. */
#include "game/actors/Eff_Zoraband/z_eff_zoraband.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: registers.
void EffZoraband_Draw(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EffZoraband* self = (EffZoraband*)thisx;

    if (self->alpha != 0) {
        MtxF mtx;

        FUN_001fe8a0(&mtx, &self->actor.modelMtx);
        Mtx_RotateYSInline(&mtx, Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + 0x8000, MTXMODE_APPLY);
        FUN_001fe898(self->unk_204, &mtx);
        FUN_0020a898(self->unk_204, 0);

        FUN_0020eac4(self->unk_200, 4, 0, 0.0f, 0.0f, 0.0f, self->alpha / 255.0f);
        FUN_001fe898(self->unk_200, &mtx);
        FUN_0020a898(self->unk_200, 0);
    }
}
#endif
}
