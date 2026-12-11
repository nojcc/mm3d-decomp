/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_ExteriorGear_Collapse in its own unit so it does not reschedule the matched functions in
 * z_obj_tokeidai.cpp. Each tumble is 0x35 (mm's 0x50, scaled to 30 frames a second). */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

#ifdef NON_MATCHING
// One long, 17 off. The ground flag and the two rotations stay in r0; the game uses r1 and r2.
void ObjTokeidai_ExteriorGear_Collapse(ObjTokeidai* self, PlayState* play) {
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.world.pos.y < 0.0f)) {
        self->actionFunc = ObjTokeidai_DoNothing;
    } else {
        self->actor.shape.rot.x += 0x35;
        self->actor.shape.rot.z += 0x35;
        Actor_MoveWithGravity(&self->actor);
        Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    }
}
#endif
}
