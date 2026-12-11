/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.c.
 * EnMttag_RaceFinish in its own unit. The body is mm's. */
#include "game/actors/En_Mt_tag/z_en_mt_tag.h"

extern "C" {

void EnMttag_RaceFinish(EnMttag* self, PlayState* play) {
    if (DECR(self->timer) == 0) {
        if (CHECK_EVENTINF(EVENTINF_11)) {
            EnMttag_ExitRace(play, TRANS_TYPE_FADE_WHITE, TRANS_TYPE_FADE_WHITE);
        } else {
            EnMttag_ExitRace(play, TRANS_TYPE_FADE_BLACK, TRANS_TYPE_FADE_BLACK);
        }
        Actor_Kill(&self->actor);
    }
}
}
