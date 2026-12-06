/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Thiefbird/z_en_thiefbird.h"

extern "C" {

void func_80C126D8(EnThiefbird* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    Math_ApproachS(&self->actor.shape.rot.x, 0x3000, 6, 0x1000);
    if (self->actor.playerHeightRel > 100.0f) {
        Actor_Kill(&self->actor);
    }
}
}
