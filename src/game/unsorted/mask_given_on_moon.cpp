/*
 * FUN_005a13cc (0x5A13CC): whether the mask with item id 24 to 47 has been given away on the Moon. It is mm's
 * CHECK_GIVEN_MASK_ON_MOON (zeldaret/mm c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/kaleido_scope/ovl_kaleido_scope/z_kaleido_mask.c) as a function: D_006568D8 is sMasksGivenOnMoonBits
 * indexed by MM3D's item id less 24, and each entry packs the byte index above the bit mask.
 */
#include "global.h"

extern "C" u16 D_006568D8[];

extern "C" bool FUN_005a13cc(s32 item) {
    if ((u32)(item - 24) < 24) {
        if (gCommonData.masksGivenOnMoon[D_006568D8[item - 24] >> 8] & (u8)D_006568D8[item - 24]) {
            return true;
        }
    }
    return false;
}
