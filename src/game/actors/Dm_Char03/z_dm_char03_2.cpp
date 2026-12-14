/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Char03/z_dm_char03.c.
 * FUN_0038265c (mm's func_80AAB5F8) in its own unit, so the store of FUN_003826d4 stays a store. objectSlot is
 * the byte at 0x28B. Named FUN_ because that slot check is a shared shape.
 * The slot test is `>= 0`; mm's `> OBJECT_SLOT_NONE` compares against -1. `this` is `self`. */
#include "game/actors/Dm_Char03/z_dm_char03.h"

extern "C" {

#define OBJECT_GI_NUTSMASK 0x1BD

void FUN_0038265c(DmChar03* self, PlayState* play) {
    s32 objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_GI_NUTSMASK);

    if (objectSlot >= 0) {
        self->objectSlot = objectSlot;
        self->actionFunc = FUN_003826d4;
    }
}
}
