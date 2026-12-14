/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Takaraya_Wall/z_obj_takaraya_wall.c.
 * ObjTakarayaWall_Update. `this` is `self`. Both oc sets are FUN_002130a4. */
#include "game/actors/Obj_Takaraya_Wall/z_obj_takaraya_wall.h"

extern "C" {

void ObjTakarayaWall_Update(Actor* thisx, PlayState* play) {
    ObjTakarayaWall* self = (ObjTakarayaWall*)thisx;

    self->actionFunc(self, play);
    FUN_002130a4(play, &play->colChkCtx, &self->columnCollider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->rowCollider.base);
}
}
