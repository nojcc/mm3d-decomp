/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Sw/z_en_sw.c.
 * FUN_002e86bc is mm's EnSw_Destroy, the destroy slot of the profile at 0x68424C; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2E86DC). */
#include "game/actors/En_Sw/z_en_sw.h"

extern "C" {

void FUN_002e86bc(Actor* thisx, PlayState* play) {
    EnSw* self = (EnSw*)thisx;

    Collider_DestroySphere(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
