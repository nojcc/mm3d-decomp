/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zod/z_en_zod.c.
 * func_80BAFF14, in its own unit so the statics in the other units stay inlined. `this` is `self`.
 * Cue 515's id 4 sets the action to func_80BAFE34. */
#include "game/actors/En_Zod/z_en_zod.h"

extern "C" {

void func_80BAFF14(EnZod* self, PlayState* play) {
    EnZod_UpdateAnimation(self);
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 4)) {
        self->actionFunc = func_80BAFE34;
    }
}
}
