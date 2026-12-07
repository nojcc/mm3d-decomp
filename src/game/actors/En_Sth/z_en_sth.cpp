/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sth/z_en_sth.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's SkelAnime_Update,
 * FUN_004cfab0; EnSth_GetInitialPanicText is static because MM3D inlines it. */
#include "game/actors/En_Sth/z_en_sth.h"

extern "C" {

static void EnSth_GetInitialPanicText(EnSth* self, PlayState* play) {
    s32 day = CURRENT_DAY - 1;
    u16 nextTextId;

    if (day < 0) {
        day = 0;
    }
    nextTextId = sSthOceanspiderhousePanicText[day];

    Message_StartTextbox(play, nextTextId, &self->actor);
}

void EnSth_PanicIdle(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnSth_GetInitialPanicText(self, play);
        self->actionFunc = EnSth_HandlePanicConversation;
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}
}
