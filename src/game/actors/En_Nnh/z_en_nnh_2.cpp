/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Nnh/z_en_nnh.c: FUN_003262d8, mm's EnNnh_Destroy by the destroy slot of
 * the actor's profile (0x67F57C). `this` is `self`. MM3D's also frees the model. */
#include "game/actors/En_Nnh/z_en_nnh.h"

extern "C" {

void FUN_003262d8(Actor* thisx, PlayState* play) {
    EnNnh* self = (EnNnh*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
