/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Oceff_Wipe3/z_oceff_wipe3.c. What differs: `this` is `self`; Destroy takes play2 with the
 * alias mm uses elsewhere; Update counts to 150 where mm counts to 100 (MM3D's frame rate), and copies the eye with
 * CopyVec3f (CopyF32), as the game goes through core registers, and passes thisx to Actor_Kill. No table or caller
 * settles the two names, so the functions keep their addresses. */
#include "game/actors/Oceff_Wipe3/z_oceff_wipe3.h"
#include "copy_vec3f.h"

extern "C" {

void FUN_00439d34(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;

    Magic_Reset(play2);
    play->msgCtx.ocarinaSongEffectActive = false;
}

void FUN_00489d8c(Actor* thisx, PlayState* play) {
    OceffWipe3* self = (OceffWipe3*)thisx;

    CopyVec3f(&self->actor.world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->counter < 150) {
        self->counter++;
    } else {
        Actor_Kill(thisx);
    }
}
}
