/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Insect/z_en_insect.c: the setups MM3D
 * calls out of line. FUN_002ae828 (mm's EnInsect_SetupSlowDown) is MM3D's out-of-line copy of the one z_en_insect.cpp
 * inlines into EnInsect_Caught; FUN_002adce4 is mm's EnInsect_SetupRunFromPlayer. Bodies as mm's but for `this`, which
 * is `self` in C++ as in zeldaret/oot3d, and the timers, drawn from FUN_001f7488, MM3D's frame-scaled Rand_S16Offset,
 * with mm's arguments.
 */
#include "game/actors/En_Insect/z_en_insect.h"

extern "C" {

void FUN_002ae828(EnInsect* self) {
    self->actionTimer = FUN_001f7488(5, 35);
    self->actionFunc = EnInsect_SlowDown;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

void FUN_002adce4(EnInsect* self) {
    self->actionTimer = FUN_001f7488(10, 40);
    self->actionFunc = EnInsect_RunFromPlayer;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

void EnInsect_SetupWalkOnWater(EnInsect* self) {
    self->actionTimer = FUN_001f7488(120, 50);
    self->unk_310 = 0;
    self->unk_30E = self->unk_310;
    self->actionFunc = EnInsect_WalkOnWater;
    self->insectFlags &= ~INSECT_FLAG_CRAWLING;
}
}
