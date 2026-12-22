/* armcc 5.04 b82 matched TU. */
/* FUN_0058b9f0 (0x58B9F0), mm's func_80B23910. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hanabi/z_en_hanabi.c.
 * As mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Hanabi/z_en_hanabi.h"

extern "C" {

void func_80B238D4(EnHanabi* self, PlayState* play); // 0x288AA0

void FUN_0058b9f0(EnHanabi* self, PlayState* play) {
    if (self->actor.home.rot.x != 0) {
        self->actionFunc = func_80B238D4;
    }
}
}
