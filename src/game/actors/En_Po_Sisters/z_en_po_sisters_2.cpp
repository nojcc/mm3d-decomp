/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * FUN_002c315c (0x2C315C) is mm's EnPoSisters_SetupAimlessIdleFlying. It has its own unit because the game calls it
 * out of line. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; the animation is an index and
 * Rand_S16Offset is MM3D's frame-scaled FUN_001f7488. */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

void FUN_002c315c(EnPoSisters* self) {
    if (self->actionFunc != FUN_0024f320) {
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)4, -3.0f);
    }
    self->idleFlyingAnimationCounter = FUN_001f7488(15, 3);
    self->poSisterFlags |=
        (POE_SISTERS_FLAG_CHECK_Z_TARGET | POE_SISTERS_FLAG_UPDATE_SHAPE_ROT | POE_SISTERS_FLAG_CHECK_AC);
    self->actionFunc = FUN_0053c7f8;
}
}
