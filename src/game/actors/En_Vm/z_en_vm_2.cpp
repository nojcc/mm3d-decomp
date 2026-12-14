/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Vm/z_en_vm.c.
 * func_808CC420, in its own unit so the statics in z_en_vm.cpp stay inlined. `this` is `self`.
 * The last frame is FUN_00240c08, kept as an s32, and the change is FUN_0046bf8c held on that frame. */
#include "game/actors/En_Vm/z_en_vm.h"

extern "C" {

void func_808CC420(EnVm* self) {
    s32 lastFrame = FUN_00240c08(&self->skelAnime, ENVM_ANIM_BEAMOS);
    f32 endFrame = lastFrame;

    FUN_0046bf8c(&self->skelAnime, ENVM_ANIM_BEAMOS, 1.0f, endFrame, endFrame, ANIMMODE_ONCE, 0.0f);
    self->actionFunc = func_808CC490;
}
}
