/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zow/z_en_zow.c.
 * func_80BDCDA8, with func_80BDC3C0 inlined. `this` is `self`. The constant vector is made at the first use, and
 * CopyVec3f copies it where the game does so through core registers (0x3468C0). */
#include "game/actors/En_Zow/z_en_zow.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// About 47 words off.
static void func_80BDC3C0(EnZowStruct* ptr, Vec3f* arg1, Vec3f* arg2, f32 arg3) {
    static Vec3fCtor D_80BDDD28(0.0f, -1.0f, 0.0f);
    s16 i;

    for (i = 0; i < 15; i++, ptr++) {
        if (ptr->unk_00 != 2) {
            ptr->unk_00 = 2;
            ptr->unk_14 = *arg1;
            CopyVec3f(&ptr->unk_20, &D_80BDDD28);
            ptr->unk_2C = *arg2;
            ptr->unk_0F = (Rand_ZeroOne() * 100.0f) + 100.0f;
            ptr->unk_04 = arg3;
            break;
        }
    }
}

void func_80BDCDA8(EnZow* self, EnZowStruct* ptr) {
    Vec3f sp84;
    Vec3f sp78;
    f32 temp_f20;
    f32 temp_f22;
    s32 i;

    for (i = 0; i < 10; i++) {
        temp_f20 = (Rand_ZeroOne() * 1.5f) + 0.5f;
        temp_f22 = Rand_ZeroOne() * 6.28f;

        sp78.y = (Rand_ZeroOne() * 3.0f) + 3.0f;
        sp78.x = sinf(temp_f22) * temp_f20;
        sp78.z = cosf(temp_f22) * temp_f20;

        sp84 = self->actor.world.pos;
        sp84.x += sp78.x * 6.0f;
        sp84.z += sp78.z * 6.0f;
        sp84.y += self->actor.depthInWater;

        func_80BDC3C0(ptr, &sp84, &sp78, 0.08f);
    }
}
#endif
}
