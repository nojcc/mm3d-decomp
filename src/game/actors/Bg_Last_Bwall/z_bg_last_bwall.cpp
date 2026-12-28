/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Last_Bwall/z_bg_last_bwall.c.
 * FUN_00582154, mm's func_80C187F8, with func_80C1886C inlined, so it is static here. `this` is `self`. The actor's
 * init, 0x473D24, sets it (0x473F84); its profile (0x65DEB8) has object 0x234, OBJECT_LAST_OBJ.
 * FUN_00473f88 is mm's BgLastBwall_Destroy; MM3D also frees the model at +0x2EC (func_0048E654, 0x473FAC). */
#include "game/actors/Bg_Last_Bwall/z_bg_last_bwall.h"

extern "C" {

static void func_80C1886C(BgLastBwall* self, PlayState* play) {
    self->actionFunc = FUN_0044334c;
}

void FUN_00582154(BgLastBwall* self, PlayState* play) {
    if (self->colliderTris.base.acFlags & AC_HIT) {
        self->colliderTris.base.acFlags &= ~AC_HIT;
        Flags_SetSwitch(play, BGLASTBWALL_GET_SWITCH_FLAG(&self->dyna.actor));
        func_80C1886C(self, play);
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->colliderTris.base);
    }
}

void FUN_00473f88(Actor* thisx, PlayState* play) {
    BgLastBwall* self = (BgLastBwall*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
