/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Niw/z_en_niw.c. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's storm timer of 15 where mm's is 10. */
#include "game/actors/En_Niw/z_en_niw.h"

extern "C" {

void EnNiw_Trigger(EnNiw* self, PlayState* play) {
    self->cuccoStormTimer = 15;
    self->nextAnimIndex = NIW_ANIM_HEAD_PECKING;
    self->niwState = NIW_STATE_ANGRY1;
    self->actionFunc = EnNiw_Upset;
}
}
