/* armcc 5.04 b82 matched TU. */
/* func_80A9CD00 (0x416EC0). From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Hakugin_Post/z_bg_hakugin_post.c. As mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's FUN_00169118 call first, which sets bit 13 of
 * entry 0 of FUN_00169074's flags. */
#include "game/actors/Bg_Hakugin_Post/z_bg_hakugin_post.h"

extern "C" {

void func_80A9CD00(BgHakuginPost* self) {
    FUN_00169118(FUN_00169074(), 0, 13, 1);
    self->actionFunc = func_80A9CD14;
}
}
