/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Vm/z_en_vm.c: EnVm_Destroy, the destroy slot of the actor's profile
 * (0x686C58), in its own unit so the functions in the other units stay as they are. `this` is `self`. MM3D's also frees
 * the skeleton. */
#include "game/actors/En_Vm/z_en_vm.h"

extern "C" {

void EnVm_Destroy(Actor* thisx, PlayState* play) {
    EnVm* self = (EnVm*)thisx;

    Collider_DestroyTris(play, &self->colliderTris);
    Collider_DestroyJntSph(play, &self->colliderJntSph);
    FUN_001fd148(&self->skelAnime);
}
}
