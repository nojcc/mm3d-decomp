/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * func_80AB64B8 is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

#ifdef NON_MATCHING
// 9 words off: the registers of the turn's step (0x3EBC50) and of the flags (0x3EBC90).
void func_80AB64B8(EnMnk* self, PlayState* play) {
    if (!(self->flags & MONKEY_FLAGS_8)) {
        FUN_004cfab0(&self->skelAnime);
        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 2, 0xBB8, 0xC8);
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_80AB63CC;
        EnMnk_Monkey_ChangeAnim(self, 9, ANIMMODE_ONCE, -5.0f);
        self->actor.velocity.y = 3.6f;
        self->actor.terminalVelocity = -9.0f;
        self->actor.gravity = -0.4f;
        self->flags &= ~MONKEY_FLAGS_1;
        self->flags &= ~MONKEY_FLAGS_4;
    } else if (self->actor.xzDistToPlayer < 100.0f) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalk(&self->actor, play, 120.0f);
    } else {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    }
}
#endif
}
