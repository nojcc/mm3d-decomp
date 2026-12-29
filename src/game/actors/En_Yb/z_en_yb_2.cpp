/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Yb/z_en_yb.c
 * EnYb_TeachingDance. Its own file, so z_en_yb.cpp's inlined helpers stay inlined there.
 * Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnYb_FinishTeachingCutscene is static: MM3D
 * inlines it. MM3D's EnYb_UpdateAnimation, inlined too, only calls SkelAnime_Update (0x33FEA0). */
#include "game/actors/En_Yb/z_en_yb.h"

extern "C" {

static void EnYb_FinishTeachingCutscene(EnYb* self) {
    if (self->csIdIndex != -1) {
        if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
            CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
        }
        self->csIdIndex = -1;
    }
}

void EnYb_TeachingDance(EnYb* self, PlayState* play) {
    EnYb_UpdateAnimation(self, play);

    if (self->teachingCutsceneTimer > 0) {
        self->teachingCutsceneTimer--;
    } else {
        EnYb_FinishTeachingCutscene(self);
        self->actionFunc = EnYb_TeachingDanceFinish;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
    EnYb_EnableProximityMusic(self);
}
}
