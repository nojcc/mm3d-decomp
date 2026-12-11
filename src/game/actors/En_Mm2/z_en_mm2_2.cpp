/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mm2/z_en_mm2.c.
 * EnMm2_WaitForRead in its own unit so it does not reschedule EnMm2_Reading. */
#include "game/actors/En_Mm2/z_en_mm2.h"

extern "C" {

void EnMm2_Reading(EnMm2* self, PlayState* play); // 0x584CEC

#ifdef NON_MATCHING
// Same size, 2 off. The 60.0f compare stays in r2; the game uses r1.
void EnMm2_WaitForRead(EnMm2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x277B, &self->actor);
        self->actionFunc = EnMm2_Reading;
    } else if ((self->actor.xzDistToPlayer < 60.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}
#endif
}
