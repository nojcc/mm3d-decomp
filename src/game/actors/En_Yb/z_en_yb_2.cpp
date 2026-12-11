/* armcc 5.04 b82. EnYb_TeachingDance is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Yb/z_en_yb.c:
 * EnYb_TeachingDance. Its own file, so z_en_yb.cpp's inlined helpers stay inlined there.
 * Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. The skeleton update is
 * SkelAnime_Update and the proximity music is the tail call Actor_PlaySeq_FlaggedKamaroDance. When the
 * timer has run out it stops the teaching cutscene, if that cutscene is the one playing, before the offer. */
#include "game/actors/En_Yb/z_en_yb.h"

extern "C" {

#ifdef NON_MATCHING
// The current cutscene id stays in r2 where the game keeps it in r1, and the flags' orr uses the other
// register from the action pointer.
void EnYb_TeachingDance(EnYb* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if (self->teachingCutsceneTimer > 0) {
        self->teachingCutsceneTimer--;
    } else {
        if (self->csIdIndex != -1) {
            if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
            }
            self->csIdIndex = -1;
        }
        self->actionFunc = EnYb_TeachingDanceFinish;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
    Actor_PlaySeq_FlaggedKamaroDance(&self->actor);
}
#endif
}
