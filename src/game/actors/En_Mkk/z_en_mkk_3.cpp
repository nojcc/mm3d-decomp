/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mkk/z_en_mkk.c.
 * func_80A4E2B8 in its own unit. The wait is 45 frames; mm's 30, scaled by 1.5 for 30 fps. `this` is `self`. */
#include "game/actors/En_Mkk/z_en_mkk.h"

extern "C" {

void func_80A4E2B8(EnMkk* self) {
    self->unk_14E = 45;
    self->unk_150 = self->actor.shape.rot.y;
    self->unk_14B &= ~1;
    self->actionFunc = func_80A4E2E8;
}
}
