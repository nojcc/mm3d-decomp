/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mm2/z_en_mm2.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * FUN_0039ff0c is mm's EnMm2_Update, in the update slot of the profile at 0x67D560 (named FUN_: other functions
 * share its code shape). */
#include "game/actors/En_Mm2/z_en_mm2.h"

extern "C" {

void EnMm2_Reading(EnMm2* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                Message_CloseTextbox(play);
                self->actionFunc = EnMm2_WaitForRead;
            }
            break;

        case TEXT_STATE_CLOSING:
            self->actionFunc = EnMm2_WaitForRead;
            break;

        default:
            break;
    }
}

void FUN_0039ff0c(Actor* thisx, PlayState* play) {
    EnMm2* self = (EnMm2*)thisx;

    self->actionFunc(self, play);
}
}
