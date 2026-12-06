/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

void func_80B9FDDC(EnZob* self, PlayState* play) {
    Message_StartTextbox(play, 0x120C, &self->actor);
    self->actionFunc = func_80BA00BC;
}

void func_80B9FE1C(EnZob* self, PlayState* play) {
    Message_StartTextbox(play, 0x1211, &self->actor);
    self->actionFunc = func_80BA00BC;
}
}
