/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hanabi/z_en_hanabi.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the third argument MM3D's
 * func_80B236C8 takes. */
#include "game/actors/En_Hanabi/z_en_hanabi.h"

extern "C" {

void func_80B238D4(EnHanabi* self, PlayState* play) {
    func_80B236C8(self, play, 0);
    if (self->actor.home.rot.x == 0) {
        self->actionFunc = func_80B23894;
    }
}
}
