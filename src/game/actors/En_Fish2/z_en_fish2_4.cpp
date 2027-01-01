/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fish2/z_en_fish2.c. FUN_002c2bf0 (mm's func_80B2938C), in its own file so
 * EnFish2_ChangeAnim stays out of line. `this` is `self`. The action it stores is FUN_005390c8 (mm's func_80B293C4).
 * FUN_00557fb8 (0x557FB8) is mm's func_80B29250, with mm's func_80B287F4 and func_80B288E8 inlined in it, and
 * FUN_002c2bf0 above. MM3D's: mm's file static D_80B2B2E4 is play's unk_CE48, and the lower bound of the speed is
 * taken where it is not above it, and stored either way (0x55801C to 0x558028); func_80B288E8 reads the point through
 * its address (0x5580E4 to 0x5580F8), where mm passes it by value. */
#include "game/actors/En_Fish2/z_en_fish2.h"

extern "C" {

static inline void func_80B287F4(EnFish2* self, s32 arg1) {
    Vec3f sp2C;

    if ((self->unk_354 != NULL) && (self->unk_2C8 == 0)) {
        if (self->unk_2C4 < 400) {
            self->unk_2C4++;
        }
        self->unk_338 = 440.0f - self->unk_2C4;
        if (!arg1) {
            self->unk_338 = 410.0f - self->unk_2C4;
        }
        Math_ApproachF(&self->unk_350->speed, (D_00675C30[4] - self->unk_330) * self->unk_338, 0.1f, 0.4f);
    }
    Math_Vec3f_Copy(&sp2C, &self->unk_350->world.pos);
    self->unk_34A = Math_Vec3f_Yaw(&self->actor.world.pos, &sp2C);
    self->unk_348 = Math_Vec3f_Pitch(&self->actor.world.pos, &sp2C);
}

static inline s32 func_80B288E8(EnFish2* self, Vec3f* vec, s32 arg2) {
    f32 temp_f2 = self->unk_350->world.pos.x - vec->x;
    f32 temp_f12 = self->unk_350->world.pos.y - vec->y;
    f32 temp_f14 = self->unk_350->world.pos.z - vec->z;
    f32 dist = sqrtf(SQ(temp_f2) + SQ(temp_f12) + SQ(temp_f14));
    f32 phi_f2;

    if (!arg2) {
        phi_f2 = 40.0f;
    } else {
        phi_f2 = self->unk_330 * 2000.0f;
        if (phi_f2 > 20.0f) {
            phi_f2 = 20.0f;
        }
    }

    if (dist < phi_f2) {
        return true;
    }

    return false;
}

void FUN_002c2bf0(EnFish2* self) {
    EnFish2_ChangeAnim(self, FISH2_ANIM_5);
    self->unk_348 = 0;
    self->actionFunc = FUN_005390c8;
}

void FUN_00557fb8(EnFish2* self, PlayState* play) {
    if (!func_80B28478(self)) {
        Math_ApproachF(&self->actor.speed, (D_00675C30[4] - self->unk_330) * 1000.0f, 0.3f, 0.3f);

        if (self->actor.speed > 4.0f) {
            self->actor.speed = 4.0f;
        } else {
            self->actor.speed = (self->actor.speed > 2.0f) ? self->actor.speed : 2.0f;
        }

        func_80B287F4(self, false);
        func_80B289DC(self, play);
        if (func_80B288E8(self, &self->unk_300, false) &&
            (((self->unk_2C8 == 0) && (play->unk_CE48 == 1)) || (self->unk_2C8 != 0))) {
            Math_Vec3f_Copy(&self->unk_30C, &self->unk_350->world.pos);
            FUN_002c2bf0(self);
        }
    }
}
}
