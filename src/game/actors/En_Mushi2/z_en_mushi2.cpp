/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mushi2/z_en_mushi2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80A6A508
 * tests unk_36A against 150 (mm's 100) and draws unk_368 from FUN_001f7488 (mm's Rand_S16Offset); it passes
 * &self->actor to the helpers (mm passes thisx: armcc then holds the pointer in a second register). func_80A69ADC
 * (inlined) divides sp40 by sp3C into a local, ratio, before its first Rand_ZeroOne call, where mm has `s32 pad2` and
 * the division inside that statement; func_80A69CE0 (inlined) picks unk_366 with a conditional expression, as
 * func_80A69ADC does, where mm has an if/else.
 * func_80A6A794 draws unk_368 from FUN_001f7488 (mm's Rand_S16Offset).
 */
#include "game/actors/En_Mushi2/z_en_mushi2.h"
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

static f32 func_80A69AA8(f32 x, f32 y, f32 z, Vec3f* pos) {
    return -((pos->x * x) + (y * pos->y) + (z * pos->z));
}

static void func_80A69ADC(Actor* thisx) {
    EnMushi2* self = (EnMushi2*)thisx;
    ObjBean* bean = self->unk_34C;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 ratio;

    if (self->unk_358 < 1.0f) {
        sp44 = Math3D_PlaneF(self->unk_310.x, self->unk_310.y, self->unk_310.z,
                             func_80A69AA8(self->unk_310.x, self->unk_310.y, self->unk_310.z, &self->actor.world.pos),
                             &bean->dyna.actor.world.pos);
        sp40 = Math3D_PlaneF(self->unk_328.x, self->unk_328.y, self->unk_328.z,
                             func_80A69AA8(self->unk_328.x, self->unk_328.y, self->unk_328.z, &self->actor.world.pos),
                             &bean->dyna.actor.world.pos);
        sp3C = Math3D_Dist1D(sp44, sp40);

        if (fabsf(sp3C) > 0.1f) {
            ratio = sp40 / sp3C;
            self->unk_360 = (Rand_ZeroOne() * 3000.0f * (self->unk_358 - 1.0f)) + ((ratio - 1.0f) * -1500.0f);
            self->unk_364 = 0;
            if (Rand_ZeroOne() < self->unk_358) {
                self->unk_366 = (sp44 >= 0.0f) ? 2000 : -2000;
            } else {
                self->unk_366 = ((s32)Rand_Next() > 0) ? 2000 : -2000;
            }
            self->unk_366 += TRUNCF_BINANG(((Rand_ZeroOne() * (1.0f - self->unk_358)) - 0.5f) * 0x400);
        } else {
            self->unk_360 = 0.0f;
            self->unk_364 = -0x8000;
            self->unk_366 = 0;
        }
    }
}

static void func_80A69CE0(Actor* thisx) {
    EnMushi2* self = (EnMushi2*)thisx;

    self->unk_360 = Rand_ZeroOne() * 1500.0f;
    self->unk_364 = 0;
    self->unk_366 = ((s32)Rand_Next() > 0) ? 2000 : -2000;
}

void func_80A6A508(Actor* thisx) {
    EnMushi2* self = (EnMushi2*)thisx;

    if (self->unk_36A > 150) {
        self->unk_35C = Rand_ZeroOne() + 1.0f;
    } else {
        self->unk_35C = (Rand_ZeroOne() * 0.8f) + 1.5f;
    }

    self->unk_368 = FUN_001f7488(10, 30);
    if (self->unk_34C == NULL) {
        func_80A69CE0(&self->actor);
    } else {
        func_80A69ADC(&self->actor);
    }
    self->actionFunc = func_80A6A5C0;
}

void func_80A6A794(EnMushi2* self) {
    if (self->unk_354 < SQ(40.0f)) {
        self->unk_368 = FUN_001f7488(2, 4);
    } else {
        self->unk_368 = FUN_001f7488(5, 10);
    }

    self->unk_35C = Rand_ZeroOne() * 0.4f;
    self->actionFunc = func_80A6A824;
}
}
