/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hsblock/z_obj_hsblock.c.
 * func_8093E10C in its own unit so it does not reschedule ObjHsblock_Update.
 * func_8093E03C is inlined: the action is cleared before the home y is copied back.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Hsblock/z_obj_hsblock.h"

extern "C" {

#ifdef NON_MATCHING
// Same size, 8 off. The three stores write back the base; the game stores the action, the y, and the flag separately.
void func_8093E10C(ObjHsblock* self, PlayState* play) {
    Math_SmoothStepToF(&self->dyna.actor.velocity.y, 16.0f, 0.1f, 0.8f, 0.0f);
    if (fabsf(Math_SmoothStepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y, 0.3f,
                                 self->dyna.actor.velocity.y, 0.3f)) < 0.001f) {
        self->actionFunc = NULL;
        CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
        self->dyna.actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    }
}
#endif
}
