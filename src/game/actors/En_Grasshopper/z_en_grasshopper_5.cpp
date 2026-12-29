/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.c.
 * EnGrasshopper_Destroy, the destroy slot of the actor's profile (0x678490). `this` is `self`. MM3D also frees unk_14C8
 * and the skeleton (0x49D98C). */
#include "game/actors/En_Grasshopper/z_en_grasshopper.h"

extern "C" {

void EnGrasshopper_Destroy(Actor* thisx, PlayState* play) {
    EnGrasshopper* self = (EnGrasshopper*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    D_0079A7E4[self->index] = false;
    FUN_0020b8b8(FUN_001f1398(), self->unk_14C8);
    self->unk_14C8 = NULL;
    FUN_001fd148(&self->skelAnime);
}
}
