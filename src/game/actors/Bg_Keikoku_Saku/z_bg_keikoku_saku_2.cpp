/* armcc 5.04 b82 matched TU. */
/* FUN_005664e4 (0x5664E4), mm's func_80A53994. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Keikoku_Saku/z_bg_keikoku_saku.c.
 * As mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Keikoku_Saku/z_bg_keikoku_saku.h"

extern "C" {

void FUN_005664e4(BgKeikokuSaku* self, PlayState* play) {
    if (self->timer == 0) {
        self->actionFunc = func_80A5389C;
    }
}
}
