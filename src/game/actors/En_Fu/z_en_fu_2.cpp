/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fu/z_en_fu.c.
 * func_809628BC, in its own unit: z_en_fu.cpp calls it, and armcc would inline it there. Function body unchanged but
 * for `this`, which is `self`. */
#include "game/actors/En_Fu/z_en_fu.h"

extern "C" {

void func_809628BC(EnFu* self) {
    self->actionFunc = func_809628D0;
}
}
