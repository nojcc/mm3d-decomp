/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tokei_Tobira/z_obj_tokei_tobira.c.
 * ObjTokeiTobira_StartCutscene. `this` is `self`. IsNext takes 0 and Queue takes 1. */
#include "game/actors/Obj_Tokei_Tobira/z_obj_tokei_tobira.h"

#define WEEKEVENTREG_59_04 PACK_WEEKEVENTREG_FLAG(59, 0x04)

extern "C" {

void ObjTokeiTobira_StartCutscene(ObjTokeiTobira* self) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_59_04);
        self->actionFunc = NULL;
        self->dyna.actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
}
