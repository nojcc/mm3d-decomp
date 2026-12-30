/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Hakaisi/z_obj_hakaisi.c.
 * func_80B14A24, func_80B14B6C and func_80B14CF8. `this` is `self`, the vector goes by value as Vec3fArg, and
 * Rand_Centered is FUN_001e8770. MM3D's: EffectSsHahen_SpawnBurst takes a model's index, 1, where mm passes
 * object_hakaisi_DL_0021B0 (0x4E5634, 0x4E54F8); func_80B14B6C plays a second sound, 0x100041B (0x4E54D8);
 * func_80B14CF8 builds its velocity and acceleration with a constructor (Vec3fCtor), which stores them through VFP,
 * where mm has initializer lists (0x438190 to 0x4381A8), and puts the radius first in pos.x's and pos.z's products,
 * where mm has the sine and the cosine first (0x4381FC, 0x438224). */
#include "game/actors/Obj_Hakaisi/z_obj_hakaisi.h"

void func_80B14A24(ObjHakaisi* self, PlayState* play, Vec3fArg vec) {
    s32 i;

    func_80B14CF8(play, vec, 100, 30, 5);

    for (i = 0; i < 5; i++) {
        vec.x += FUN_001e8770() * 20.0f;
        vec.y += Rand_ZeroOne() * 5.0f;
        vec.z += FUN_001e8770() * 20.0f;
        EffectSsHahen_SpawnBurst(play, &vec, 5.0f, 0, 20, 15, 3, OBJECT_HAKAISI, 10, 1);
    }
}

void func_80B14B6C(ObjHakaisi* self, PlayState* play, Vec3fArg vec, s16 arg3) {
    s32 i;
    s16 temp_s1;
    Vec3f sp6C;

    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WALL_BROKEN);
    Actor_PlaySfx(&self->dyna.actor, 0x100041B);

    for (i = 0; i < 5; i++) {
        temp_s1 = Rand_Next();

        sp6C.x = (Math_SinS(temp_s1) * 15.0f) + vec.x;
        sp6C.y = (Rand_ZeroOne() * 3.0f) + vec.y;
        sp6C.z = (Math_CosS(temp_s1) * 15.0f) + vec.z;

        EffectSsHahen_SpawnBurst(play, &sp6C, 10.0f, 0, arg3, 30, 2, OBJECT_HAKAISI, 15, 1);
    }

    func_80B14CF8(play, vec, 100, 50, 20);
}

void func_80B14CF8(PlayState* play, Vec3fArg vec, s16 arg2, s16 arg3, s32 arg4) {
    static Color_RGBA8 sPrimColor = { 170, 130, 90, 255 };
    static Color_RGBA8 sEnvColor = { 100, 60, 20, 0 };
    s32 i;
    s16 temp_s0;
    Vec3f pos;
    Vec3fCtor velocity(0.0f, 0.0f, 0.0f);
    Vec3fCtor accel(0.0f, 0.0f, 0.0f);
    f32 temp_f20;
    f32 temp_f22;

    for (i = 0; i < arg4; i++) {
        temp_f20 = Rand_ZeroOne() * 30.0f;
        temp_f22 = Rand_ZeroOne() * 1.5f;
        temp_s0 = Rand_Next();

        pos.x = (temp_f20 * Math_SinS(temp_s0)) + vec.x;
        pos.y = (FUN_001e8770() * 4.0f) + vec.y;
        pos.z = (temp_f20 * Math_CosS(temp_s0)) + vec.z;

        velocity.x += temp_f22 * Math_SinS(temp_s0);
        velocity.y += FUN_001e8770() + 0.5f;
        velocity.z += temp_f22 * Math_CosS(temp_s0);

        accel.x = -0.1f * velocity.x;
        accel.y = -0.1f * velocity.y;
        accel.z = -0.1f * velocity.z;

        func_800B0EB0(play, &pos, &velocity, &accel, &sPrimColor, &sEnvColor, arg2, arg3, 10);
    }
}
