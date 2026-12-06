/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Drs/z_en_drs.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the EnDrs it is rather than cast from Actor. */
#include "game/actors/En_Drs/z_en_drs.h"

extern "C" {

void EnDrs_Init(EnDrs* self, PlayState* play) {
    self->moonMaskObjectSlot = SubS_GetObjectSlot(OBJECT_MSMO, play);
    self->actionFunc = EnDrs_Setup;
}
}
