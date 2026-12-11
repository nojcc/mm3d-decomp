/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80938504 in its own unit so it does not reschedule the matched functions in z_obj_bean.cpp.
 * The angle step is 1600, mm's 2400 times 2/3. func_80938588 is inlined. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_809385A8(ObjBean* self, PlayState* play); // 0x314EE4

#ifdef NON_MATCHING
// Same size, 12 off. this stays in r5 and the 0x200 base in r4; the game keeps this in r4.
static void func_80938588(ObjBean* self) {
    self->unk_1AC = 0;
    self->unk_1AE = 3000;
    self->actionFunc = func_809385A8;
}

void func_80938504(ObjBean* self, PlayState* play) {
    self->unk_1AC -= 1600;
    self->dyna.actor.scale.y = Math_SinS(self->unk_1AC) * 0.17434467f;
    self->dyna.actor.scale.x = self->dyna.actor.scale.z = Math_CosS(self->unk_1AC) * 0.12207746f;
    if (self->unk_1AC < 6372) {
        func_80938588(self);
    }
}
#endif
}
