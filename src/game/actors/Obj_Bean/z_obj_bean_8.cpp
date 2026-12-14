/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80937C30, in its own unit so the static copy in z_obj_bean.cpp stays inlined. `this` is `self`.
 * The first two draws are FUN_001f7488; unk_1F6 is FUN_00376320. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80937C30(ObjBean* self) {
    self->unk_1E8 = func_80937CA0;
    self->unk_1EC = FUN_001f7488(12, 40);
    self->unk_1F0 = FUN_001f7488(200, 400);
    self->unk_1F2 = 20;
    self->unk_1F6 = FUN_00376320(100, 800);
    self->unk_1F8 = 20;
}
}
