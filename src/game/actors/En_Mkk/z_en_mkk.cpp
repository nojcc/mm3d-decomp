/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mkk/z_en_mkk.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80A4E100 sets
 * primColorSelect to 4 (mm's 3), and func_80A4E190's timer is scaled to 30 frames a second, the mm value
 * (Rand_ZeroOne() * 20.0f + 10) times 3.0f / 2.0f, rounded. func_80A4E190 is static (MM3D inlines it). */
#include "game/actors/En_Mkk/z_en_mkk.h"

extern "C" {

static void func_80A4E190(EnMkk* self) {
    self->unk_14E = ((s32)(Rand_ZeroOne() * 20.0f) + 10) * 3.0f / 2.0f + 0.5f;
    if (self->unk_149 != 0) {
        self->unk_149--;
    }
    self->actionFunc = func_80A4E1F0;
}

void func_80A4E100(EnMkk* self, PlayState* play) {
    s32 newAlpha;

    if (self->unk_14B & 4) {
        newAlpha = self->alpha + 15;
    } else {
        newAlpha = self->alpha + 5;
    }
    if (newAlpha >= 255) {
        self->primColorSelect = 4;
        self->collider.base.acFlags |= AC_ON;
        self->alpha = 255;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        self->unk_14B &= ~4;
        func_80A4E190(self);
    } else {
        self->alpha = newAlpha;
    }
}
}
