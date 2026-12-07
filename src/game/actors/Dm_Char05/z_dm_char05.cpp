/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char05/z_dm_char05.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * func_80AACAE4 gives the Couple's Mask only when the current entrance's scene (entrance >> 9) is not 14, and
 * compares the cue's startFrame with curFrame (mm's compares curFrame with startFrame). */
#include "game/actors/Dm_Char05/z_dm_char05.h"

extern "C" {

void func_80AACAE4(DmChar05* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_564)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_564);

        if (play->csCtx.actorCues[cueChannel]->id == 2) {
            if ((gCommonData.entrance >> 9) != 14 &&
                play->csCtx.actorCues[cueChannel]->startFrame == play->csCtx.curFrame) {
                Item_Give(play, ITEM_MASK_COUPLE);
            }
            self->unk_18E = 1;
            self->unk_190.x = play->csCtx.actorCues[cueChannel]->startPos.x;
            self->unk_190.y = play->csCtx.actorCues[cueChannel]->startPos.y;
            self->unk_190.z = play->csCtx.actorCues[cueChannel]->startPos.z;
        } else {
            self->unk_18E = 0;
        }
    }
}
}
