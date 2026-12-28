/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baba/z_en_baba.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and EnBaba_Idle's talk range,
 * which is 110.0f in MM3D (100.0f in mm). EnBaba_MoveForward (static: MM3D inlines it) increments the waypoint
 * in its end test, `++self->waypoint >= self->path->count`, where mm increments it first: the game compares the
 * sign-extended value it has just stored.
 * EnBaba_FollowSchedule_Talk changes the animation back to BOMB_SHOP_LADY_ANIM_WALKING_HOLDING_BAG
 * (Actor_ChangeAnimationByInfo2) before it closes the message window, which MM3D does with
 * FUN_001d17fc(MessageMgr_Get()->window, 1) where mm sets msgMode to MSGMODE_TEXT_CLOSING and stateTimer to 4.
 * FUN_0035320c is mm's EnBaba_Destroy, by the destroy slot of the actor's profile (named FUN_: other functions share
 * its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x35322C). */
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
    // MM3D looks for EnSob1's own number. mm's EnSob1 has EnOssan's by mistake, and mm looks for that.
    self->bombShopkeeper = (EnSob1*)SubS_FindActor(play, &self->bombShopkeeper->actor, ACTORCAT_NPC, ACTOR_EN_SOB1);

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

void EnBaba_GiveBlastMask(EnBaba* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->stateFlags |= BOMB_SHOP_LADY_STATE_GAVE_BLAST_MASK;
        self->actionFunc = EnBaba_GaveBlastMask;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_BLAST, 300.0f, 300.0f);
    }
}

void EnBaba_FollowSchedule_Talk(EnBaba* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_EVENT) || (talkState == TEXT_STATE_DONE)) && Message_ShouldAdvance(play)) {
        Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnBabaAnimationInfo, BOMB_SHOP_LADY_ANIM_WALKING_HOLDING_BAG);
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->actionFunc = EnBaba_FollowSchedule;
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
}

void FUN_0035320c(Actor* thisx, PlayState* play) {
    EnBaba* self = (EnBaba*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
