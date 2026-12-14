/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c.
 * BgDanpeiMovebg_Init, in its own unit so the statics in the other units stay inlined. `this` is `self`.
 * The type is params shifted by 14. An empty object slot is less than 0. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

extern "C" {

void BgDanpeiMovebg_Init(Actor* thisx, PlayState* play) {
    BgDanpeiMovebg* self = (BgDanpeiMovebg*)thisx;

    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    self->objectSlot = SubS_GetObjectSlot(D_80AF7530[BGDANPEIMOVEBG_GET_TYPE(thisx)], play);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->dyna.actor);
    }
    self->actionFunc = func_80AF6EA8;
}
}
