/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Heishi/z_en_heishi.c.
 * FUN_003cf50c is mm's EnHeishi_Destroy, by the destroy slot of the actor's profile at 0x678954 (named FUN_: other
 * functions share its code shape). `this` is `self`. MM3D's also frees the skeleton (FUN_001fd148, 0x3CF530). */
#include "game/actors/En_Heishi/z_en_heishi.h"

extern "C" {

void FUN_003cf50c(Actor* thisx, PlayState* play) {
    EnHeishi* self = (EnHeishi*)thisx;

    Collider_DestroyCylinder(play, &self->colliderCylinder);
    FUN_001fd148(&self->skelAnime);
}
}
