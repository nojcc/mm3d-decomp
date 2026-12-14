/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Taru/z_obj_taru.c.
 * func_80B9C1A0, in its own unit so the static in z_obj_taru.cpp stays inlined. `this` is `self`.
 * IsNext's second argument is 0 and Queue's is 1. */
#include "game/actors/Obj_Taru/z_obj_taru.h"

extern "C" {

void func_80B9C1A0(ObjTaru* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        Flags_SetSwitch(play, OBJ_TARU_GET_SWITCH_FLAG(&self->dyna.actor));
        Actor_Kill(&self->dyna.actor);
        return;
    }

    CutsceneManager_Queue(self->dyna.actor.csId, 1);
}
}
