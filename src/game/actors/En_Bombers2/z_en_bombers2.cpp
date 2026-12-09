/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers2/z_en_bombers2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * EnBombers2_AwaitTalk: it offers talk while yawDiffAbs <= 0x3BB4 (mm's < 0x3BB5, the same range).
 * EnBombers2_SetupTalking is static (MM3D inlines it). sTextIds is game data (sEnBombers2TextIds). */
#include "game/actors/En_Bombers2/z_en_bombers2.h"

extern "C" {

void EnBombers2_SetupAwaitTalk(EnBombers2* self) {
    if (!self->hasMovedAside) {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_TAUNT, 1.0f);
    } else {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_IDLE, 1.0f);
    }
    self->action = ENBOMBERS2_ACTION_WAITING;
    self->actionFunc = EnBombers2_AwaitTalk;
}

static void EnBombers2_SetupTalking(EnBombers2* self) {
    if ((self->textIdIndex == 0) || (self->textIdIndex == 1)) {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_ARM_SWIPE, 1.0f);
    } else {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_TALK_HANDS_ON_HIPS, 1.0f);
    }

    self->animPhase = 0;
    if (self->hasMovedAside) {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_SALUTE, 1.0f);
    }
    self->action = ENBOMBERS2_ACTION_TALKING;
    self->actionFunc = EnBombers2_Talking;
}

void EnBombers2_AwaitTalk(EnBombers2* self, PlayState* play) {
    s32 yawDiffAbs;
    s16 yawDiff;
    Player* player;

    yawDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    yawDiffAbs = ABS_ALT(yawDiff);
    player = GET_PLAYER(play);

    switch (player->transformation) {
        case PLAYER_FORM_GORON:
        case PLAYER_FORM_ZORA:
            self->textIdIndex = 1;
            self->talkState = TEXT_STATE_EVENT;
            break;

        case PLAYER_FORM_DEKU:
        case PLAYER_FORM_HUMAN:
            self->textIdIndex = 2;
            self->talkState = TEXT_STATE_EVENT;
            break;

        default:
            break;
    }
    if (self->hasMovedAside) {
        self->textIdIndex = 7;
    }
    self->actor.textId = sEnBombers2TextIds[self->textIdIndex];

    if (Text_GetFaceReaction(play, FACE_REACTION_SET_BOMBERS_HIDEOUT_GUARD) != 0) {
        self->actor.textId = Text_GetFaceReaction(play, FACE_REACTION_SET_BOMBERS_HIDEOUT_GUARD);
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->bodyRotTargetAngle = self->actor.world.rot.y;
        SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_TO_BOMBERS_GUARD);
        EnBombers2_SetupTalking(self);
        return;
    }
    if (yawDiffAbs <= 0x3BB4) {
        Actor_OfferTalk(&self->actor, play, 70.0f);
    }
}
}
