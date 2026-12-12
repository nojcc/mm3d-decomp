/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char03/z_dm_char03.c.
 * FUN_003826d4 (mm's func_80AAB644). `this` is `self`. Cue 136's start position is copied into offset when its id is 4.
 */
#include "game/actors/Dm_Char03/z_dm_char03.h"

extern "C" {

void FUN_003826d4(DmChar03* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, 136)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, 136);

        if (play->csCtx.actorCues[cueChannel]->id == 4) {
            self->unk_18E = true;
            self->offset.x = play->csCtx.actorCues[cueChannel]->startPos.x;
            self->offset.y = play->csCtx.actorCues[cueChannel]->startPos.y;
            self->offset.z = play->csCtx.actorCues[cueChannel]->startPos.z;
        }
    }
}
}
