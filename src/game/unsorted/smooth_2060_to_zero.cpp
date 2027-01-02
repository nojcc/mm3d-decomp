/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char01/z_dm_char01.c.
 * FUN_002ad104 (0x2AD104) is mm's func_80AA90F4. MM3D's: the speed is unk_2060 in place of unk_348. */
#include "game/actors/Dm_Char01/z_dm_char01.h"

extern "C" {

void FUN_002ad104(DmChar01* self, PlayState* play) {
    Math_SmoothStepToF(&self->unk_2060, 0.0f, 0.02f, 0.8f, 0.4f);
}
}
