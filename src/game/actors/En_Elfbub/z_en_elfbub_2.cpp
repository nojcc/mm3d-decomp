/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Elfbub/z_en_elfbub.c.
 * EnElfbub_Update, in its own unit so the matched functions in z_en_elfbub.cpp stay as they are.
 * `this` is `self`. The focus height is the shape's y offset. */
#include "game/actors/En_Elfbub/z_en_elfbub.h"

extern "C" {

void EnElfbub_Update(Actor* thisx, PlayState* play) {
    EnElfbub* self = (EnElfbub*)thisx;

    Collider_UpdateCylinder(&self->actor, &self->collider);
    self->actionFunc(self, play);
    Actor_SetFocus(&self->actor, self->actor.shape.yOffset);
}
}
