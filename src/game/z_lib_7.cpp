/* armcc 5.04 b82 matched TU. */
/* Math_CosU and Math_SinU, MM3D's unsigned forms of mm's Math_CosS and Math_SinS (src/code/z_lib.c in
 * zeldaret/mm), written from the game's code: where mm calls coss and sins, these read a 256-entry table
 * (D_0062F680) by the angle's top byte and step linearly by its low byte. In their own unit: defined in
 * z_lib.cpp, armcc inlines them into Lib_Vec3f_TranslateAndRotateY, which the game calls them from. FUN_001ee2a0
 * (NON_MATCHING) reads the same table for a float angle. */
#include "global.h"

extern "C" {

f32 Math_CosU(u16 angle) {
    f32 frac = (angle & 0xFF) / 256.0f;
    SinCosEntry* entry = &D_0062F680[angle >> 8];

    return entry->cos + entry->cosStep * frac;
}

f32 Math_SinU(u16 angle) {
    f32 frac = (angle & 0xFF) / 256.0f; // how far the angle is past the table's entry
    SinCosEntry* entry = &D_0062F680[angle >> 8];

    return entry->sin + entry->sinStep * frac;
}

#ifdef NON_MATCHING
// 7 words off: the scheduling of the x < 0.0f test's vmrs and the sinStep load, and the literal pool's order.
// The sine of a float angle, 256 a turn, from the same table: the whole part's low byte picks the entry.
f32 FUN_001ee2a0(f32 x) {
    f32 a = fabsf(x);
    u16 i;
    f32 frac;
    SinCosEntry* entry;

    if (a >= 65536.0f) {
        a = FUN_00224454(a, 65536.0f);
    }
    i = a;
    frac = a - i;
    entry = &D_0062F680[i & 0xFF];
    if (x < 0.0f) {
        return -(entry->sin + frac * entry->sinStep);
    }
    return entry->sin + frac * entry->sinStep;
}
#endif
}
