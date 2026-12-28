/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Estone/z_en_estone.c.
 * FUN_0024c908 is mm's EnEstone_Inactive, mm's body; MM3D's timer is at +0x218. EnEstone_Active (0x55FBE0) stores it
 * as actionFunc. */
#include "game/actors/En_Estone/z_en_estone.h"

extern "C" {

void FUN_0024c908(EnEstone* self, PlayState* play) {
    if (self->timer == 0) {
        Actor_Kill(&self->actor);
    }
}
}
