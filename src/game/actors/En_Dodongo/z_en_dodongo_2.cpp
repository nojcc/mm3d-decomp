/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.c:
 * func_80877424. Its own static func_80877494, so z_en_dodongo.cpp's copy stays out of line for the functions
 * that call it. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. Animation_OnFrame is
 * FUN_0022dc60(&skelAnime, 0.0f, 2.0f / 3), and the inlined setup plays its animation by index. */
#include "game/actors/En_Dodongo/z_en_dodongo.h"

extern "C" {

void func_80877424(EnDodongo* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->timer != 0) {
        self->timer--;
    }

    if (self->timer == 0) {
        if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3)) {
            func_80877494(self);
        }
    }
}
}
