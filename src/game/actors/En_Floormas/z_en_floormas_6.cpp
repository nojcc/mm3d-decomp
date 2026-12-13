/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Floormas/z_en_floormas.c. func_808D0CE4.
 * `this` is `self`.
 * MM3D's: the walk is FUN_0051719c of index 7 at 1.5, and the wait is FUN_001f7488(2, 4). */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

#ifdef NON_MATCHING
// 14 off, two short. The play-speed store is predicated, where the game branches and rebuilds the skeleton base.
void func_808D0CE4(EnFloormas* self) {
    if (self->actionFunc != func_808D0F80) {
        FUN_0051719c(&self->skelAnime, FLOORMAS_ANIM_WALK, 1.5f);
    } else {
        self->skelAnime.playSpeed = 1.5f;
    }
    self->unk_18E = FUN_001f7488(2, 4);
    self->actor.speed = 1.5f;
    self->actionFunc = func_808D0D70;
}
#endif
}
