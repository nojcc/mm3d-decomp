/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Kakera/z_eff_ss_kakera.c.
 * Function bodies unchanged. D_8097EAE4 is this file's data, placed at its address (symbols/data.csv). The
 * addresses come from the file's function table at 0x66C2C4 (func_8097E368, then func_8097E384, FUN_002a29f8 and
 * FUN_002f4780 three times each); FUN_002f4780 inlines FUN_002a29f8, so the two have the same bytes. */
#include "global.h"

extern "C" {

f32 D_8097EAE4[] = { 1.0f, 100.0f, 40.0f, 5.0f, 100.0f, 40.0f, 5.0f, 100.0f, 40.0f, 5.0f };

f32 func_8097E368(f32 arg0, s32 index) {
    return 1.0f;
}

f32 func_8097E384(f32 arg0, s32 index) {
    if (D_8097EAE4[index] < arg0) {
        return D_8097EAE4[index] / arg0;
    } else {
        return 1.0f;
    }
}

f32 FUN_002a29f8(f32 arg0, s32 index) {
    f32 square = SQ(arg0);

    if (D_8097EAE4[index] < square) {
        return D_8097EAE4[index] / square;
    } else {
        return 1.0f;
    }
}

f32 FUN_002f4780(f32 arg0, s32 index) {
    return FUN_002a29f8(arg0, index);
}
}
