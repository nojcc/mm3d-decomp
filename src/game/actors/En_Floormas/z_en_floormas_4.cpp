/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D108C, in its own unit so the one-caller statics in z_en_floormas.cpp stay inlined.
 * MM3D's: the turn animation is index 3. Morphing to it is FUN_00515538, and playing it backwards
 * is FUN_0046bf8c from FUN_00240c0c's last frame. */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

void func_808D108C(EnFloormas* self) {
    s16 sp36;

    self->actor.speed = 0.0f;
    sp36 = self->unk_190 - self->actor.shape.rot.y;
    if (sp36 > 0) {
        FUN_00515538(&self->skelAnime, FLOORMAS_ANIM_TURN, -3.0f);
    } else {
        FUN_0046bf8c(&self->skelAnime, FLOORMAS_ANIM_TURN, -1.0f, FUN_00240c0c(&self->skelAnime, FLOORMAS_ANIM_TURN),
                     0.0f, ANIMMODE_ONCE, -3.0f);
    }

    if (self->actor.scale.x > 0.009f) {
        self->unk_190 = sp36 * (1.0f / 15.0f);
    } else {
        FUN_004f7144(&self->skelAnime, SkelAnime_GetPlaySpeed(&self->skelAnime) * 2.0f);
        self->unk_190 = sp36 * (2.0f / 15.0f);
    }

    self->actionFunc = func_808D11BC;
}
}
