/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.c.
 * FUN_00260e40, mm's EnKakasi_ValidatePictograph, in its own unit. The flag is the scarecrow pictograph.
 * Another game copy shares the code shape, so the name is FUN_. `this` is `self`. */
#include "game/actors/En_Kakasi/z_en_kakasi.h"

extern "C" {

s32 FUN_00260e40(PlayState* play, Actor* thisx) {
    return Snap_ValidatePictograph(play, thisx, PICTO_VALID_SCARECROW, &thisx->focus.pos, &thisx->shape.rot, 280.0f,
                                   1800.0f, -1);
}
}
