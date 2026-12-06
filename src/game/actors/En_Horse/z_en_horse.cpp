/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * Function body unchanged but for the order of the multiplications' operands, which is MM3D's. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void EnHorse_RandomOffset(Vec3f* src, f32 dist, Vec3f* dst) {
    dst->x = (((2.0f * dist) * Rand_ZeroOne()) + src->x) - dist;
    dst->y = (((2.0f * dist) * Rand_ZeroOne()) + src->y) - dist;
    dst->z = (((2.0f * dist) * Rand_ZeroOne()) + src->z) - dist;
}
}
