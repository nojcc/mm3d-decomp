/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mkk/z_en_mkk.c: func_80A4E60C, which
 * calls func_80A4E2B8 out of line (MM3D's copy at 0x303B50) where z_en_mkk.cpp's func_80A4E1F0 inlines it, and
 * func_80A4EF74, which calls func_80A4EDF0 (z_en_mkk.cpp) out of line where armcc would inline it in one unit.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. func_80A4E2B8 is declared
 * here, as in mm's file, because z_en_mkk.cpp defines it static. */
#include "game/actors/En_Mkk/z_en_mkk.h"

extern "C" {

void func_80A4E2B8(EnMkk* self);

void func_80A4E60C(EnMkk* self, PlayState* play) {
    if (self->collider.base.atFlags & AT_HIT) {
        self->collider.base.atFlags &= ~(AT_ON | AT_HIT);
    }
    if ((self->actor.velocity.y < 0.0f) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->unk_149 = 2;
        self->collider.base.atFlags &= ~AT_ON;
        func_80A4E2B8(self);
    }
}

void func_80A4EF74(EnMkk* self, PlayState* play) {
    s32 newAlpha = self->alpha - 20;

    if (newAlpha <= 0) {
        if (self->unk_14B & 8) {
            Actor_SetScale(&self->actor, 0.01f);
            self->primColorSelect = 0;
            self->unk_149 = 0;
            Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
            Math_Vec3f_Copy(&self->unk_154, &self->actor.world.pos);
            Math_Vec3f_Copy(&self->unk_160, &self->actor.world.pos);
            self->actor.speed = 0.0f;
            self->actor.velocity.y = 0.0f;
            func_80A4EDF0(self);
        } else {
            Actor_Kill(&self->actor);
        }
    } else {
        self->alpha = newAlpha;
        self->actor.world.pos.x += 0.3f + (3.0f * Rand_ZeroOne());
        self->actor.world.pos.y += 0.5f + (3.5f * Rand_ZeroOne());
        self->unk_16C.x -= 0.3f + (3.0f * Rand_ZeroOne());
        self->unk_16C.y += 0.5f + (3.5f * Rand_ZeroOne());
        self->unk_154.z += 0.3f + (3.0f * Rand_ZeroOne());
        self->unk_154.y += 0.5f + (3.5f * Rand_ZeroOne());
        self->unk_160.z -= 0.3f + (3.0f * Rand_ZeroOne());
        self->unk_160.y += 0.5f + (3.5f * Rand_ZeroOne());
    }
}
}
