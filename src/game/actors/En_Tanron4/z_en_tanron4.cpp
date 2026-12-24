/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Tanron4/z_en_tanron4.c. FUN_0040384c, mm's EnTanron4_Destroy by the destroy
 * slot of the actor's profile (0x685340). mm's is empty; MM3D's frees the skeleton. */
#include "game/actors/En_Tanron4/z_en_tanron4.h"

extern "C" {

void FUN_0040384c(Actor* thisx, PlayState* play) {
    EnTanron4* self = (EnTanron4*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
