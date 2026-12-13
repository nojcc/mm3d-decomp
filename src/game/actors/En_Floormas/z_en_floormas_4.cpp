/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D108C, in its own unit so the one-caller statics in z_en_floormas.cpp stay inlined.
 * MM3D's: the turn animation is index 3. Morphing to it is FUN_00515538, and playing it backwards
 * is FUN_0046bf8c from FUN_00240c0c's last frame. The last frame is kept as an s32 so the return
 * is used whole. */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

#ifdef NON_MATCHING
// 42 off, four short. playSpeed is stored at the actor offset where the game recomputes a base at the
// skeleton, and the two angle multiplies are interleaved with that store.
void func_808D108C(EnFloormas* self) {
    s16 sp36 = self->unk_190 - self->actor.shape.rot.y;

    self->actor.speed = 0.0f;
    if (sp36 > 0) {
        FUN_00515538(&self->skelAnime, FLOORMAS_ANIM_TURN, -3.0f);
    } else {
        s32 lastFrame = FUN_00240c0c(&self->skelAnime, FLOORMAS_ANIM_TURN);

        FUN_0046bf8c(&self->skelAnime, FLOORMAS_ANIM_TURN, -1.0f, lastFrame, 0.0f, ANIMMODE_ONCE, -3.0f);
    }

    if (self->actor.scale.x > 0.009f) {
        self->unk_190 = sp36 * (1.0f / 15.0f);
    } else {
        self->skelAnime.playSpeed *= 2.0f;
        self->unk_190 = sp36 * (2.0f / 15.0f);
    }

    self->actionFunc = func_808D11BC;
}
#endif
}
