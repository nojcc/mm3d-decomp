/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dnp/z_en_dnp.c.
 * func_80B3D558, in its own unit so the matched functions in the other units stay as they are. `this` is `self`.
 * IsNext takes 0 and Queue takes 1. The week-event flag is byte 23, mask 0x20. */
#include "game/actors/En_Dnp/z_en_dnp.h"

#define WEEKEVENTREG_23_20 PACK_WEEKEVENTREG_FLAG(23, 0x20)

extern "C" {

void func_80B3D558(EnDnp* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_23_20);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
