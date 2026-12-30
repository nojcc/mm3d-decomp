/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Js/z_en_js.c.
 * func_8096A2C0, in its own unit so the matched functions in the other units stay as they are. `this` is `self`.
 * It is NON_MATCHING. MM3D's: the animation goes through EnJsSkeleton_MorphToLoop (z_en_js.h), and giving the mask
 * also queues two Bombers' Notebook events, 242 and 243. */
#include "game/actors/En_Js/z_en_js.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game sets r1 to the animation before it loads s0 with 0.0f (0x30F8F0), where armcc loads s0 first.
// The call is in EnJsSkeleton_MorphToLoop.
void func_8096A2C0(EnJs* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        EnJsSkeleton_MorphToLoop(&self->skelAnime, ENJS_ANIM_STANDING, 0.0f);
    }
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_8096A1E8;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
        Message_BombersNotebookQueueEvent(play, 242, -1);
        Message_BombersNotebookQueueEvent(play, 243, 123);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_FIERCE_DEITY, 10000.0f, 1000.0f);
    }
}
#endif
}
