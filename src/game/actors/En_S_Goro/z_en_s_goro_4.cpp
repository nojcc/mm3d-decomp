/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_S_Goro/z_en_s_goro.c.
 * EnSGoro_Sleep, unchanged but for `this`, which is `self`. FUN_003b52f0 is where mm has EnSGoro_SleepTalk and
 * FUN_003dc818 where it has EnSGoro_UpdateSleeping. */
#include "game/actors/En_S_Goro/z_en_s_goro.h"

extern "C" {

void EnSGoro_Sleep(EnSGoro* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x23A, &self->actor);
        self->actionFunc = (EnSGoroActionFunc)FUN_003b52f0;
    } else if (self->actor.isLockedOn) {
        Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
    }
    FUN_003dc818(self, play);
}
}
