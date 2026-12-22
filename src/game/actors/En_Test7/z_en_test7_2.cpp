/* armcc 5.04 b82 matched TU. */
/* FUN_00287594 (0x287594), mm's EnTest7_WarpCsWait. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test7/z_en_test7.c.
 * As mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, with mm's EnTest7_SetupAction written out.
 * MM3D's waits until 203 where mm waits until 130. */
#include "game/actors/En_Test7/z_en_test7.h"

extern "C" {

void EnTest7_WarpCsWarp(EnTest7* self, PlayState* play); // 0x313DC0

void FUN_00287594(EnTest7* self, PlayState* play) {
    if (self->timer >= 203) {
        self->actionFunc = EnTest7_WarpCsWarp;
    }
}
}
