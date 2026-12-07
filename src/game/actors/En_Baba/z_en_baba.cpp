/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baba/z_en_baba.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and EnBaba_Idle's talk range,
 * which is 110.0f in MM3D (100.0f in mm). EnBaba_MoveForward (static: MM3D inlines it) increments the waypoint
 * in its end test, `++self->waypoint >= self->path->count`, where mm increments it first: the game compares the
 * sign-extended value it has just stored. */
#include "game/actors/En_Baba/z_en_baba.h"

extern "C" {

void EnBaba_GaveBlastMask(EnBaba* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnBaba_HandleConversation(self, play);
        self->actionFunc = EnBaba_Talk;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}
static s32 EnBaba_FindBombShopkeeper(EnBaba* self, PlayState* play) {
    //! The bomb shopkeeper is an EnSob1, but initializes itself with id `ACTOR_EN_OSSAN`
    //! Note if there are other `EnOssan` actors, it may find that instance instead
    //! in which case `EnSob1` struct acceses would be incorrect
    self->bombShopkeeper = (EnSob1*)SubS_FindActor(play, &self->bombShopkeeper->actor, ACTORCAT_NPC, ACTOR_EN_OSSAN);

    if (self->bombShopkeeper != NULL) {
        return true;
    }
    return false;
}

void EnBaba_Idle(EnBaba* self, PlayState* play) {
    if ((self->stateFlags & BOMB_SHOP_LADY_STATE_AUTOTALK) || (self->bombShopkeeper != NULL) ||
        EnBaba_FindBombShopkeeper(self, play)) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            EnBaba_HandleConversation(self, play);
            if (self->stateFlags & BOMB_SHOP_LADY_STATE_AUTOTALK) {
                self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            }
            self->actionFunc = EnBaba_Talk;
        } else if (self->actor.xzDistToPlayer < 110.0f) {
            if (self->stateFlags & BOMB_SHOP_LADY_STATE_AUTOTALK) {
                self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            }
            Actor_OfferTalk(&self->actor, play, 110.0f);
        }
    }
}

static s32 EnBaba_MoveForward(EnBaba* self, f32 speedTarget) {
    s16 rotStep;
    s32 reachedEnd = false;
    Vec3f point;

    Math_SmoothStepToF(&self->actor.speed, speedTarget, 0.4f, 1000.0f, 0.0f);
    rotStep = self->actor.speed * 400.0f;
    if (SubS_CopyPointFromPath(self->path, self->waypoint, &point) &&
        SubS_MoveActorToPoint(&self->actor, &point, rotStep)) {
        if (++self->waypoint >= self->path->count) {
            reachedEnd = true;
        }
    }
    return reachedEnd;
}

void EnBaba_Walk(EnBaba* self, PlayState* play) {
    if (EnBaba_MoveForward(self, 1.0f)) {
        self->waypoint = 0;
    }
}
}
