/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char03/z_dm_char03.c.
 * DmChar03_Draw. `this` is `self`; the skeleton is drawn by MM3D's SkelAnime_DrawOpa, without mm's limb callbacks
 * (0x41D034), the mask by FUN_003b921c, and there is no Gfx_SetupDL25_Opa. */
#include "game/actors/Dm_Char03/z_dm_char03.h"

extern "C" {

void DmChar03_Draw(Actor* thisx, PlayState* play) {
    DmChar03* self = (DmChar03*)thisx;

    if (!self->unk_18E) {
        if (Cutscene_IsCueInChannel(play, 136) && (play->csCtx.actorCues[Cutscene_GetCueChannel(play, 136)]->id != 1)) {
            SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
        }
    } else {
        FUN_003b921c(play, self);
    }
}
}
