/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elforg/z_en_elforg.c.
 * EnElforg_FairyCollected is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Elforg/z_en_elforg.h"

extern "C" {

#ifdef NON_MATCHING
void EnElforg_FairyCollected(EnElforg* self, PlayState* play) {
    EnElforg_CirclePlayer(self, play);

    if (self->timer > 120) {
        Actor_Kill(&self->actor);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_PL_CHIBI_FAIRY_HEAL);
    }

    if ((self->timer == 20) && (play->msgCtx.ocarinaMode != 0x1A) && (play->msgCtx.ocarinaMode != 0x19) &&
        (play->msgCtx.ocarinaMode != 0x18) && (play->msgCtx.ocarinaMode != 0x1B) &&
        (play->msgCtx.ocarinaMode != 0x26) && (play->msgCtx.ocarinaMode != 0x12)) {
        Message_StartTextbox(play, 0x11, NULL);
    }
}
#endif
}
