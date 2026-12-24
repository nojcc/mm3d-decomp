/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Snowwd/z_en_snowwd.c: FUN_003d56a4, mm's EnSnowwd_Destroy by the destroy
 * slot of the actor's profile (0x6837BC). `this` is `self`. MM3D's also frees the model. */
#include "game/actors/En_Snowwd/z_en_snowwd.h"

extern "C" {

void FUN_003d56a4(Actor* thisx, PlayState* play) {
    EnSnowwd* self = (EnSnowwd*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
