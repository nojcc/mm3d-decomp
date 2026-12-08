/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ik/z_en_ik.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnIk_Block calls
 * FUN_00376e60 where mm calls EnIk_CheckActions: that name is not confirmed yet. */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

void EnIk_Block(EnIk* self, PlayState* play) {
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->colliderTris.base);
    if (SkelAnime_Update(&self->skelAnime)) {
        self->timer--;
        if (self->timer == 0) {
            FUN_00376e60(self, play);
        }
    }
}
}
