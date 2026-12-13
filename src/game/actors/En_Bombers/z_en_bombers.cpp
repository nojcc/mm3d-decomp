/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers/z_en_bombers.c.
 * EnBombers_Sitting also eases headRotX. mm eases only headRotZ. `this` is `self`. */
#include "game/actors/En_Bombers/z_en_bombers.h"

extern "C" {

void EnBombers_Sitting(EnBombers* self, PlayState* play) {
    Math_SmoothStepToS(&self->headRotZ, self->headRotTargetZ, 1, 0x3E8, 0);
    Math_SmoothStepToS(&self->headRotX, self->headRotTargetX, 1, 0x3E8, 0);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->headRotTargetZ = 0;
        self->actionFunc = EnBombers_TalkWhileSitting;
    } else {
        Actor_OfferTalk(&self->actor, play, 70.0f);
    }
}
}
