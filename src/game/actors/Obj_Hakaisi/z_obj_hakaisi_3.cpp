/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Hakaisi/z_obj_hakaisi.c.
 * func_80B14B6C (FUN_004e54bc) and func_80B14CF8 (FUN_0043816c) are NON_MATCHING: see the comments on them.
 * `this` is `self`. */
#include "game/actors/Obj_Hakaisi/z_obj_hakaisi.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: two sounds are played, and the position is taken by address and copied for FUN_0043816c. 10 words off: where
// the two vectors are on the stack (0x4E5524).
void FUN_004e54bc(ObjHakaisi* self, PlayState* play, Vec3f* vec, s16 arg3) {
    s32 i;
    s16 temp_s1;
    Vec3f sp6C;
    Vec3f sp;

    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WALL_BROKEN);
    Actor_PlaySfx(&self->dyna.actor, 0x100041B);

    for (i = 0; i < 5; i++) {
        temp_s1 = Rand_Next();

        sp6C.x = (Math_SinS(temp_s1) * 15.0f) + vec->x;
        sp6C.y = (Rand_ZeroOne() * 3.0f) + vec->y;
        sp6C.z = (Math_CosS(temp_s1) * 15.0f) + vec->z;

        EffectSsHahen_SpawnBurst(play, &sp6C, 10.0f, 0, arg3, 30, 2, 0x1C2, 15, 1);
    }

    CopyVec3f(&sp, vec);
    FUN_0043816c(play, &sp, 100, 50, 20);
}
#endif
#ifdef NON_MATCHING
// MM3D's: the position is taken by address, and the speeds are zeroed one by one (0x438190). 30 words off: where the
// vectors are on the stack (0x438188).
void FUN_0043816c(PlayState* play, Vec3f* vec, s16 arg2, s16 arg3, s32 arg4) {
    static Color_RGBA8 sPrimColor = { 170, 130, 90, 255 };
    static Color_RGBA8 sEnvColor = { 100, 60, 20, 0 };
    s32 i;
    s16 temp_s0;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;
    f32 temp_f20;
    f32 temp_f22;

    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = 0.0f;

    for (i = 0; i < arg4; i++) {
        temp_f20 = Rand_ZeroOne() * 30.0f;
        temp_f22 = Rand_ZeroOne() * 1.5f;
        temp_s0 = Rand_Next();

        pos.x = (Math_SinS(temp_s0) * temp_f20) + vec->x;
        pos.y = (FUN_001e8770() * 4.0f) + vec->y;
        pos.z = (Math_CosS(temp_s0) * temp_f20) + vec->z;

        velocity.x += temp_f22 * Math_SinS(temp_s0);
        velocity.y += FUN_001e8770() + 0.5f;
        velocity.z += temp_f22 * Math_CosS(temp_s0);

        accel.x = -0.1f * velocity.x;
        accel.y = -0.1f * velocity.y;
        accel.z = -0.1f * velocity.z;

        func_800B0EB0(play, &pos, &velocity, &accel, &sPrimColor, &sEnvColor, arg2, arg3, 10);
    }
}
#endif
}
