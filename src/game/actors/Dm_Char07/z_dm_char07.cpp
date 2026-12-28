/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Char07/z_dm_char07.c: FUN_0041e69c, mm's DmChar07_Update by the update slot of
 * the actor's profile (0x669D10). `this` is `self`. */
#include "game/actors/Dm_Char07/z_dm_char07.h"

extern "C" {

void FUN_0041e69c(Actor* thisx, PlayState* play) {
    DmChar07* self = (DmChar07*)thisx;

    self->actionFunc(self, play);
}
}
