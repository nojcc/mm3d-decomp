/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigokuta/z_en_bigokuta.c.
 * Function body unchanged. */
#include "game/actors/En_Bigokuta/z_en_bigokuta.h"

extern "C" {

s32 EnBigokuta_ValidatePictograph(PlayState* play, Actor* thisx) {
    return Snap_ValidatePictograph(play, thisx, PICTO_VALID_BIG_OCTO, &thisx->focus.pos, &thisx->shape.rot, 280.0f,
                                   1800.0f, -1);
}
}
