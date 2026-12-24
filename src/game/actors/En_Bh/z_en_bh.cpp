/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bh/z_en_bh.c. FUN_002db72c, mm's EnBh_Destroy by the destroy slot of the actor's
 * profile (0x670EB4). mm's is empty; MM3D's frees the skeleton. */
#include "game/actors/En_Bh/z_en_bh.h"

extern "C" {

void FUN_002db72c(Actor* thisx, PlayState* play) {
    EnBh* self = (EnBh*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
