/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * func_80BBC37C, in its own unit so func_80BBAFFC stays a call. `this` is `self`.
 * Cue 515's id 3 sets the action to func_80BBC298. */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

void func_80BBC37C(EnZos* self, PlayState* play) {
    func_80BBAFFC(self, play);
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 3)) {
        self->actionFunc = func_80BBC298;
    }
}
}
