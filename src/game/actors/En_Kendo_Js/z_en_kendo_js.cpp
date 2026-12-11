/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the play state MM3D's
 * EnKendoJs_SetupMessageStateHandler takes (mm's takes the actor alone). */
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

extern "C" {

#define ENKENDOJS_START_MSG(self, play, textId)       \
    Message_StartTextbox(play, textId, &self->actor); \
    self->curTextId = textId;

void EnKendoJs_AwaitFinalMessage(EnKendoJs* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWORDSMANS_SCHOOL_HEART_PIECE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SWORDSMANS_SCHOOL_HEART_PIECE);
            ENKENDOJS_START_MSG(self, play, 0x272F);
        } else {
            ENKENDOJS_START_MSG(self, play, 0x2730);
        }
        EnKendoJs_SetupMessageStateHandler(self, play);
        player->stateFlags1 &= ~PLAYER_STATE1_20;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 1000.0f, PLAYER_IA_MINUS1);
    }
}

#ifdef NON_MATCHING
// 43 words off, compiler: Vec3f return. The game copies startPos for the by-value targetPos with ldrd/strd into a
// 16-byte frame and keeps its address in r7; armcc copies it word by word into 12 bytes, which moves every register.
static s32 EnKendoJs_MovePlayerToPos(PlayState* play, Vec3f targetPos) {
    Player* player = GET_PLAYER(play);
    f32 distXZ;
    f32 controlStickMagnitude;
    s16 controlStickAngle;

    controlStickAngle = Math_Vec3f_Yaw(&player->actor.world.pos, &targetPos);
    distXZ = Math_Vec3f_DistXZ(&player->actor.world.pos, &targetPos);

    if (distXZ < 20.0f) {
        controlStickMagnitude = 10.0f;
    } else if (distXZ < 40.0f) {
        controlStickMagnitude = 40.0f;
    } else {
        controlStickMagnitude = 80.0f;
    }

    play->isOverrideInputOn = true;
    Actor_SetControlStickData(play, &play->overrideInput, controlStickMagnitude, controlStickAngle);

    if (distXZ < 20.0f) {
        return true;
    }
    return false;
}

void EnKendoJs_MovePlayerToStartNoviceCourse(EnKendoJs* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f startPos = self->actor.world.pos;

    startPos.z += 200.0f;

    if (EnKendoJs_MovePlayerToPos(play, startPos)) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            player->stateFlags1 &= ~PLAYER_STATE1_20;
            EnKendoJs_SpawnLog(self, play, 0);
            ENKENDOJS_START_MSG(self, play, 0x271A);
            EnKendoJs_SetupMessageStateHandler(self, play);
        } else {
            Actor_OfferTalk(&self->actor, play, 800.0f);
        }
    }
}
#endif
}
