/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wdhand/z_en_wdhand.c.
 * EnWdhand_FailedToGrabPlayer, with EnWdhand_SetupReturnToIdle inlined. Function bodies as mm's but for `this`,
 * which is `self` in C++ as in zeldaret/oot3d. MM3D's differences: the skeleton update is FUN_004cfab0, and the
 * timer is 120 (mm: 80), scaled to 30 frames a second. */
#include "game/actors/En_Wdhand/z_en_wdhand.h"

extern "C" {

static void EnWdhand_SetupReturnToIdle(EnWdhand* self) {
    s32 i;

    Animation_MorphToLoop(&self->skelAnime, DEXIHAND_ANIM_IDLE, -10.0f);

    for (i = 0; i < ARRAY_COUNT(self->limbRotations); i++) {
        self->limbRotations[i].z = Rand_S16Offset(0x1800, 0x1000);
    }
    self->timer = 120;
    self->actionFunc = EnWdhand_ReturnToIdle;
}

void EnWdhand_FailedToGrabPlayer(EnWdhand* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        EnWdhand_SetupReturnToIdle(self);
    }
}
}
