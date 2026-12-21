/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80937FB0, in its own unit so z_obj_bean.cpp's callers keep calling it out of line. `this` is `self`. Body
 * unchanged. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80937FC8(ObjBean* self, PlayState* play); // 0x3EC9FC

void func_80937FB0(ObjBean* self) {
    self->unk_1E0 = 0;
    self->actionFunc = func_80937FC8;
}
}
