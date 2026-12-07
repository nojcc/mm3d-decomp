/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kendo_Kanban/z_obj_kendo_kanban.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the cylinder's position,
 * which is float in MM3D (Cylinderf), so ObjKendoKanban_UpdateCollision moves it without mm's TRUNCF_BINANG.
 * ObjKendoKanban_UpdateCollision is static: MM3D inlines it. */
#include "game/actors/Obj_Kendo_Kanban/z_obj_kendo_kanban.h"

extern "C" {

static void ObjKendoKanban_UpdateCollision(ObjKendoKanban* self, PlayState* play) {
    if ((self->actionFunc != ObjKendoKanban_Tumble) && (self->actionFunc != ObjKendoKanban_Settled)) {
        if (self->colliderTris.base.acFlags & AC_HIT) {
            self->colliderTris.base.acFlags &= ~AC_HIT;
            ObjKendoKanban_SetupTumble(self, play);
        }

        Collider_UpdateCylinder(&self->actor, &self->colliderCylinder);
        self->colliderCylinder.dim.pos.z -= 20.0f * Math_CosS(self->actor.shape.rot.y);
        self->colliderCylinder.dim.pos.x -= 20.0f * Math_SinS(self->actor.shape.rot.y);

        if (self->actionFunc == ObjKendoKanban_DoNothing) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->colliderTris.base);
        }
        FUN_002130a4(play, &play->colChkCtx, &self->colliderCylinder.base);
    }
}

void ObjKendoKanban_Update(Actor* thisx, PlayState* play) {
    ObjKendoKanban* self = (ObjKendoKanban*)thisx;

    self->actionFunc(self, play);
    ObjKendoKanban_UpdateCollision(self, play);
}
}
