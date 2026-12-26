/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Test7/z_en_test7.c.
 * EnTest7_AddFeather, in its own unit so the matched functions in the other units stay as they are.
 * MM3D's: the position is copied with CopyVec3f, the sines and cosines are Math_SinU and Math_CosU, the horizontal
 * speed is 2/3 of mm's (mm's 4.0f and 2.0f, each times 2/3 for 30 frames a second), and a feather lasts 90 frames
 * where mm has 60. */
#include "copy_vec3f.h"
#include "game/actors/En_Test7/z_en_test7.h"

extern "C" {

void EnTest7_AddFeather(OwlWarpFeather* feather, Vec3f* pos, s32 isPosYRand) {
    s16 yaw = Rand_ZeroOne() * 0xFFFF;
    f32 velocityXZ;
    CopyVec3f(&feather->pos, pos);
    if (isPosYRand) {
        feather->pos.x += Math_CosU(yaw) * 0.0f;
        feather->pos.y += (Rand_ZeroOne() * 100.0f) - 20.0f;
        feather->pos.z += Math_SinU(yaw) * 0.0f;
    }
    velocityXZ = (Rand_ZeroOne() * (4.0f * 2.0f / 3.0f)) + (2.0f * 2.0f / 3.0f);
    feather->velocity.x = Math_CosU(yaw) * velocityXZ;
    feather->velocity.y = Rand_ZeroOne();
    feather->velocity.z = Math_SinU(yaw) * velocityXZ;
    feather->accel.x = 0.0f;
    feather->accel.y = 0.0f;
    feather->accel.z = 0.0f;
    feather->scale = 0.25f;
    feather->rot.x = Rand_ZeroOne() * 0x10000;
    feather->rot.y = Rand_ZeroOne() * 0x10000;
    feather->rot.z = Rand_ZeroOne() * 0x10000;
    feather->unk_04 = 90;
    if (Rand_ZeroOne() < 0.9f) {
        feather->type = OWL_WARP_FEATHER_TYPE_1;
        feather->rot.x = Rand_ZeroOne() * 0x10000;
        feather->rot.y = Rand_ZeroOne() * 0x10000;
        feather->rot.z = Rand_ZeroOne() * 0x10000;
        feather->angularVelocity.x = 0;
        feather->angularVelocity.y = 0;
        feather->angularVelocity.z = 0;
    } else {
        feather->type = OWL_WARP_FEATHER_TYPE_2;
        feather->rot.x = 0;
        feather->rot.y = 0;
        feather->rot.z = Rand_ZeroOne() * 5000.0f;
        feather->angularVelocity.x = 0;
        feather->angularVelocity.y = (Rand_ZeroOne() * 8000.0f) + 2000.0f;
        if (Rand_ZeroOne() > 0.5f) {
            feather->angularVelocity.y = -feather->angularVelocity.y;
        }
        feather->angularVelocity.z = 0;
    }
}
}
