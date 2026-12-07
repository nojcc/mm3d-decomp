/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char06/z_dm_char06.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Dm_Char06/z_dm_char06.h"

extern "C" {

void DmChar06_HandleCutscene(DmChar06* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_463)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_463);

        if ((play->csCtx.curFrame >= play->csCtx.actorCues[cueChannel]->startFrame) &&
            (play->csCtx.actorCues[cueChannel]->endFrame >= play->csCtx.curFrame)) {
            if (play->csCtx.actorCues[cueChannel]->id == 1) {
                self->alpha = 255;
            } else if (play->csCtx.actorCues[cueChannel]->id == 2) {
                f32 lerp =
                    1.0f - Environment_LerpWeight(play->csCtx.actorCues[cueChannel]->endFrame,
                                                  play->csCtx.actorCues[cueChannel]->startFrame, play->csCtx.curFrame);
                self->alpha = 255 * lerp;
            }
        }
    }
}
}
