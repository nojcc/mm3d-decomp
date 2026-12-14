/* armcc 5.04 b82 matched TU. NON_MATCHING: see the functions. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kitan/z_en_kitan.c.
 * EnKitan_TalkAfterGivingPrize. `this` is `self`. The skeleton update is FUN_004cfab0, the chuckle animation is
 * index 0, and once the talk is accepted it calls FUN_0059c4f0 with the player and the actor's id.
 * EnKitan_Appear. The skeleton update is FUN_004cfab0, and once it has finished scaling the timer is 900, mm's 600.
 * EnKitan_WaitForPrizeTextboxClosed does not match (NON_MATCHING): the flag and the action store are scheduled apart.
 * EnKitan_Leave. The skeleton update is FUN_004cfab0, and the scale shrinks by 0.7. */
#include "game/actors/En_Kitan/z_en_kitan.h"

extern "C" {

void FUN_0059c4f0(Player* player, s16 actorId); // 0x59C4F0

#ifdef NON_MATCHING
// 4 words off, same length. The copied yaw is in r0 and play is moved into r1 before the store; the game keeps the
// yaw in r1 and sets this up before the store. The oc set is FUN_002130a4.
void EnKitan_Update(EnKitan* self, PlayState* play) {
    if (self->actor.draw != NULL) {
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc(self, play);
}
#endif

#ifdef NON_MATCHING
// 8 words off, same length. The action pointer is in r0 and the text id is loaded before the action store; the
// animation index is hoisted above the flag clear, which stays in r0.
void EnKitan_TalkAfterGivingPrize(EnKitan* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnKitan_Talk;
        Message_ContinueTextbox(play, 0x04B5);
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Animation_MorphToLoop(&self->skelAnime, NULL, -5.0f);
        FUN_0059c4f0(GET_PLAYER(play), self->actor.id);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}
#endif

#ifdef NON_MATCHING
// 8 off, same length. The action pointer is stored before the flag, and -1 is materialised at the tail
// call. The game ors the flags first and sets up 1000.0f and -1 before either store.
void EnKitan_WaitForPrizeTextboxClosed(EnKitan* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = EnKitan_TalkAfterGivingPrize;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}
#endif

void EnKitan_Appear(EnKitan* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (self->timer > 0) {
        self->timer--;
        self->actor.scale.x = self->actor.scale.x * 0.3f + 0.0105f;
        Actor_SetScale(&self->actor, self->actor.scale.x);
    } else {
        Actor_SetScale(&self->actor, 0.015f);
        self->actionFunc = EnKitan_WaitForPlayer;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->timer = 900;
    }
}

void EnKitan_Leave(EnKitan* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (self->timer > 0) {
        self->timer--;
        self->actor.scale.x *= 0.7f;
        Actor_SetScale(&self->actor, self->actor.scale.x);
    } else {
        Actor_Kill(&self->actor);
    }
}
}
