/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mm/z_en_mm.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the flag the N64 game keeps
 * in gSaveContext.unk_1014, which is in MM3D's SaveData (include/z3Dsave.h); EnMm_SetupAction is static here because
 * MM3D inlines it. */
#include "game/actors/En_Mm/z_en_mm.h"

extern "C" {

static void EnMm_SetupAction(EnMm* self, EnMmActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void func_80965BBC(EnMm* self) {
    EnMm_SetupAction(self, func_8096611C);
    self->actor.room = -1;
    if (self->actor.parent->id == ACTOR_PLAYER) {
        gCommonData.save.stoneSetFlag = 1;
    }
}
}
