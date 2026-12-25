/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Oceff_Wipe4/z_oceff_wipe4.c. What differs: `this` is `self`; Destroy takes play2 with the
 * alias mm uses elsewhere, deletes MM3D's model and sets a flag of the camera; Update counts to 75 where mm counts to
 * 50 (MM3D's frame rate), and copies the eye with CopyVec3f (CopyF32), as the game goes through core registers, and
 * passes thisx to Actor_Kill. No table or caller settles the two names, so the functions keep their addresses. */
#include "game/actors/Oceff_Wipe4/z_oceff_wipe4.h"
#include "copy_vec3f.h"

extern "C" {

void FUN_00439e90(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    OceffWipe4* self = (OceffWipe4*)thisx;

    Magic_Reset(play2);
    play->msgCtx.ocarinaSongEffectActive = false;
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
    FUN_001c10f0(self->camera);
}

void FUN_00489fa4(Actor* thisx, PlayState* play) {
    OceffWipe4* self = (OceffWipe4*)thisx;

    CopyVec3f(&self->actor.world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->counter < 75) {
        self->counter++;
    } else {
        Actor_Kill(thisx);
    }
}
}
