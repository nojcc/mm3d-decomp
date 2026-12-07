/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Yb/z_en_yb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnYb_UpdateAnimation
 * only updates the skeleton (mm uses PlayerAnimation_Update while animIndex is above 0), and EnYb_ReceiveMask queues
 * three Bombers' Notebook events (62, 80 and 15, with GI_MASK_KAMARO) once the mask is given, which mm does later.
 * EnYb_UpdateAnimation and EnYb_EnableProximityMusic are static: MM3D inlines them. */
#include "game/actors/En_Yb/z_en_yb.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: this + 0x800 for shadowPos.y is formed in r1 where the game keeps this + 0xA00 in r0. MM3D compares
// the floor's height above the old position.
void EnYb_ActorShadowFunc(Actor* thisx, Lights* mapper, PlayState* play) {
    Vec3f oldPos;
    EnYb* self = (EnYb*)thisx;

    if (self->alpha > 0) {
        if (self->animIndex == 2) {
            f32 tempScale = (((27.0f - self->shadowPos.y) + self->actor.world.pos.y) * ((1 / 2.25f) * 0.001f)) + 0.01f;
            self->actor.scale.x = tempScale;
        }
        Math_Vec3f_Copy(&oldPos, &self->actor.world.pos);
        Math_Vec3f_Copy(&self->actor.world.pos, &self->shadowPos);
        func_800B4AEC(play, &self->actor, 50.0f);

        if (self->actor.floorHeight > oldPos.y) {
            self->actor.world.pos.y = self->actor.floorHeight;
        } else {
            self->actor.world.pos.y = oldPos.y;
        }

        ActorShadow_DrawCircle(&self->actor, mapper, play);
        Math_Vec3f_Copy(&self->actor.world.pos, &oldPos);
        self->actor.scale.x = 0.01f;
    }
}
#endif

static void EnYb_UpdateAnimation(EnYb* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
}

static void EnYb_EnableProximityMusic(EnYb* self) {
    Actor_PlaySeq_FlaggedKamaroDance(&self->actor);
}

void EnYb_ReceiveMask(EnYb* self, PlayState* play) {
    EnYb_UpdateAnimation(self, play);
    // Player is parent: receiving the Kamaro mask
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = EnYb_SetupLeaving;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_KAMAROS_MASK, GI_MASK_KAMARO);
        Message_BombersNotebookQueueEvent(play, 80, GI_MASK_KAMARO);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_KAMARO, GI_MASK_KAMARO);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_KAMARO, 10000.0f, 100.0f);
    }
    EnYb_EnableProximityMusic(self);
}

static void func_80BFA2FC(PlayState* play) {
    if (func_001F3D5C(ITEM_MASK_KAMARO) == ITEM_MASK_KAMARO) {
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_KAMAROS_MASK, -1);
        Message_BombersNotebookQueueEvent(play, 0x50, -1);
    }
    Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_KAMARO, -1);
}

void EnYb_SetupLeaving(EnYb* self, PlayState* play) {
    EnYb_UpdateAnimation(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = EnYb_Talk;
        // I am counting on you
        Message_StartTextbox(play, 0x147D, &self->actor);
        func_80BFA2FC(play);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
    EnYb_EnableProximityMusic(self);
}
}
