/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ma_Yts/z_en_ma_yts.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d; MM3D inlines every call of EnMaYts_SetFaceExpression and armlink removed it (symbols/removed.csv).
 */
#include "game/actors/En_Ma_Yts/z_en_ma_yts.h"

extern "C" {

void EnMaYts_SetFaceExpression(EnMaYts* self, s16 overrideEyeTexIndex, s16 mouthTexIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthTexIndex;
    if (self->overrideEyeTexIndex == 0) {
        self->eyeTexIndex = 0;
    }
}

void EnMaYts_SetupStartDialogue(EnMaYts* self) {
    EnMaYts_SetFaceExpression(self, 0, 0);
    self->actionFunc = EnMaYts_StartDialogue;
}
}
