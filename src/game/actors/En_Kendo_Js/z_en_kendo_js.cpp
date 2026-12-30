/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the play state MM3D's
 * EnKendoJs_SetupMessageStateHandler takes (mm's takes the actor alone). EnKendoJs_Update's skeleton update is
 * FUN_004cfab0, and its
 * training-area clamp keeps the player at actor.z + 80 (0x47F6B0; mm: 70) and always stores z (0x47F690 to 0x47F6A4).
 * EnKendoJs_UpdateCollider and EnKendoJs_KeepPlayerInTrainingArea are static: MM3D inlines them. */
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

#ifdef NON_MATCHING
// 20 and 17 words off, one word long. The game compares the saved copy of the distance (0x50DDB8, 0x4E3158) and copies
// x and y of startPos with one ldrd (0x50DD84, 0x4E3124). MM3D's stick magnitudes are 2/3 of mm's (0x50DEB4 to
// 0x50DEC0).
static s32 EnKendoJs_MovePlayerToPos(PlayState* play, Vec3fArg targetPos) {
    Player* player = GET_PLAYER(play);
    f32 distXZ;
    f32 controlStickMagnitude;
    s16 controlStickAngle;

    controlStickAngle = Math_Vec3f_Yaw(&player->actor.world.pos, &targetPos);
    distXZ = Math_Vec3f_DistXZ(&player->actor.world.pos, &targetPos);

    if (distXZ < 20.0f) {
        controlStickMagnitude = 10.0f * 2.0f / 3.0f;
    } else if (distXZ < 40.0f) {
        controlStickMagnitude = 40.0f * 2.0f / 3.0f;
    } else {
        controlStickMagnitude = 80.0f * 2.0f / 3.0f;
    }

    play->isOverrideInputOn = true;
    Actor_SetControlStickData(play, &play->overrideInput, controlStickMagnitude, controlStickAngle);

    if (distXZ < 20.0f) {
        return true;
    }
    return false;
}
#endif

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
// 8 words off: the prologue's two moves (0x47F600), which registers hold the z and the 80 (0x47F670 to 0x47F680), and
// the order of two constants.
static void EnKendoJs_UpdateCollider(EnKendoJs* self, PlayState* play) {
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}

static void EnKendoJs_KeepPlayerInTrainingArea(EnKendoJs* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 zClamp = self->actor.world.pos.z + 80.0f;

    if (ENKENDOJS_GET_LOCATION(&self->actor) != ENKENDOJS_IN_BACK_ROOM) {
        player->actor.world.pos.z = (player->actor.world.pos.z > zClamp) ? player->actor.world.pos.z : zClamp;
    }
}

void EnKendoJs_Update(EnKendoJs* self, PlayState* play) {
    self->actionFunc(self, play);

    FUN_004cfab0(&self->skelAnime);
    Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
    EnKendoJs_UpdateCollider(self, play);
    EnKendoJs_KeepPlayerInTrainingArea(self, play);
}
#endif

#ifdef NON_MATCHING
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

// MM3D also calls FUN_0061c1bc on the main camera (0x4E31C8 to 0x4E31D0).
void EnKendoJs_MovePlayerToStartExpertCourse(EnKendoJs* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f startPos = self->actor.world.pos;

    startPos.z += 300.0f;

    if (EnKendoJs_MovePlayerToPos(play, startPos)) {
        self->numLogs = 0;
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        FUN_0061c1bc(play->cameraPtrs[CAM_ID_MAIN], true);
        self->actionFunc = EnKendoJs_ExpertCourse;
    }
}
#endif
}
