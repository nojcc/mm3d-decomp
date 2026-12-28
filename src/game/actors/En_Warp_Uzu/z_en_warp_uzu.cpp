/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Warp_Uzu/z_en_warp_uzu.c: FUN_00433550, mm's EnWarpUzu_Destroy by the destroy
 * slot of the actor's profile (0x686E50). `this` is `self`. MM3D's also frees the model (0x433570). */
#include "game/actors/En_Warp_Uzu/z_en_warp_uzu.h"

extern "C" {

void FUN_00433550(Actor* thisx, PlayState* play) {
    EnWarpUzu* self = (EnWarpUzu*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->model);
}
}
