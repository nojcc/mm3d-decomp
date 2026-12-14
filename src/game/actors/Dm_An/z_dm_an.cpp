/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_An/z_dm_an.c.
 * DmAn_Init. `this` is `self`. Anju's object is 0x1A and the Moon's Mask is OBJECT_MSMO. */
#include "game/actors/Dm_An/z_dm_an.h"

#define OBJECT_AN4 0x1A

extern "C" {

void DmAn_Init(Actor* thisx, PlayState* play) {
    DmAn* self = (DmAn*)thisx;

    self->an4ObjectSlot = SubS_GetObjectSlot(OBJECT_AN4, play);
    self->msmoObjectSlot = SubS_GetObjectSlot(OBJECT_MSMO, play);
    self->actionFunc = DmAn_WaitForObject;
}
}
