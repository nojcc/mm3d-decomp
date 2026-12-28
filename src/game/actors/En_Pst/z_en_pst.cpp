/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pst/z_en_pst.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnPst_ProcessScheduleOutput,
 * EnPst_SetOfferItemModeOnScreen and EnPst_HandleSchedule are static: MM3D inlines them. mm's sScheduleScripts is
 * sEnPstScheduleScripts, data at 0x00681BE4.
 * EnPst_Talk inlines EnPst_HandleLetterDay1 and EnPst_HandleLetterDay2 (static). MM3D's there: when the script run
 * is D_00681AA4 it calls FUN_0059c4f0 with the player and the actor's id, and it clears bit 0x40 of stateFlags after
 * setting actionFunc. EnPst_ChooseBehaviour reads the item with FUN_0046870c(play, 0) and no message-state
 * switch (mm tests TEXT_STATE_CHOICE, TEXT_STATE_EVENT and TEXT_STATE_PAUSE_MENU).
 * FUN_003280e8 is mm's EnPst_Destroy, by the destroy slot of the actor's profile (named FUN_: other functions share
 * its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x328108). */
#include "game/actors/En_Pst/z_en_pst.h"

extern "C" {

static s32 EnPst_SetOfferItemModeOnScreen(EnPst* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
    return true;
}

static s32 EnPst_ProcessScheduleOutput(EnPst* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    s32 ret = false;

    self->stateFlags = 0;

    switch (scheduleOutput->result) {
        case POSTBOX_SCH_AVAILABLE:
            ret = EnPst_SetOfferItemModeOnScreen(self, play, scheduleOutput);
            break;

        case POSTBOX_SCH_CHECKED_BY_POSTMAN:
            ret = true;
            break;

        default:
            break;
    }
    return ret;
}

static void EnPst_HandleSchedule(EnPst* self, PlayState* play) {
}

void EnPst_FollowSchedule(EnPst* self, PlayState* play) {
    s16 params = self->actor.params;
    ScheduleOutput scheduleOutput;

    if (!Schedule_RunScript(play, sEnPstScheduleScripts[params], &scheduleOutput) ||
        ((self->scheduleResult != scheduleOutput.result) &&
         !EnPst_ProcessScheduleOutput(self, play, &scheduleOutput))) {
        self->actor.shape.shadowDraw = NULL;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        scheduleOutput.result = POSTBOX_SCH_NONE;
    } else {
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    }
    self->scheduleResult = scheduleOutput.result;
    EnPst_HandleSchedule(self, play);
}

static s32 EnPst_HandleLetterDay1(EnPst* self) {
    switch (self->actor.params) {
        case POSTBOX_SOUTH_UPPER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_SOUTH_UPPER_CLOCKTOWN);

        case POSTBOX_NORTH_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_NORTH_CLOCKTOWN);

        case POSTBOX_EAST_UPPER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_EAST_UPPER_CLOCKTOWN);

        case POSTBOX_EAST_LOWER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_EAST_LOWER_CLOCKTOWN);

        case POSTBOX_SOUTH_LOWER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_SOUTH_LOWER_CLOCKTOWN);

        default:
            return false;
    }
}

static s32 EnPst_HandleLetterDay2(EnPst* self) {
    switch (self->actor.params) {
        case POSTBOX_SOUTH_UPPER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_POSTMAN_CHECKED_SOUTH_UPPER_CLOCKTOWN);

        case POSTBOX_NORTH_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_POSTMAN_CHECKED_NORTH_CLOCKTOWN);

        case POSTBOX_EAST_UPPER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_POSTMAN_CHECKED_EAST_UPPER_CLOCKTOWN);

        case POSTBOX_EAST_LOWER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_POSTMAN_CHECKED_EAST_LOWER_CLOCKTOWN);

        case POSTBOX_SOUTH_LOWER_CLOCKTOWN:
            return CHECK_WEEKEVENTREG(WEEKEVENTREG_POSTMAN_CHECKED_SOUTH_LOWER_CLOCKTOWN);

        default:
            return false;
    }
}

void EnPst_Talk(EnPst* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        if (self->msgScript == D_00681AA4) {
            FUN_0059c4f0(GET_PLAYER(play), self->actor.id);
        }
        if (EnPst_HandleLetterDay1(self) != self->isLetterToKafeiDeposited) {
            switch (gCommonData.save.day) {
                case 1:
                    SET_WEEKEVENTREG(WEEKEVENTREG_LETTER_TO_KAFEI_SENT_IN_TIME);
                    break;

                case 2:
                    if (EnPst_HandleLetterDay2(self)) {
                        SET_WEEKEVENTREG(WEEKEVENTREG_LETTER_TO_KAFEI_SENT_LATE);
                    } else {
                        SET_WEEKEVENTREG(WEEKEVENTREG_LETTER_TO_KAFEI_SENT_IN_TIME);
                    }
                    break;

                default:
                    SET_WEEKEVENTREG(WEEKEVENTREG_LETTER_TO_KAFEI_SENT_LATE);
                    break;
            }
        }
        SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        self->msgScriptPos = 0;
        self->actionFunc = EnPst_FollowSchedule;
        self->stateFlags &= ~0x40;
    }
}

s32 EnPst_ChooseBehaviour(Actor* thisx, PlayState* play) {
    EnPst* self = (EnPst*)thisx;
    s32 scriptBranch = 0;

    switch (self->behaviour) {
        case POSTBOX_BEHAVIOUR_WAIT_FOR_ITEM: {
            s32 itemAction = FUN_0046870c(play, 0);

            if ((itemAction == PLAYER_IA_LETTER_TO_KAFEI) || (itemAction == PLAYER_IA_LETTER_MAMA)) {
                self->exchangeItemAction = itemAction;
                self->behaviour++;
                scriptBranch = 1;
            } else if (itemAction < 0) {
                self->behaviour++;
                scriptBranch = 3;
            } else if (itemAction != PLAYER_IA_NONE) {
                self->behaviour++;
                scriptBranch = 2;
            }
        } break;

        case POSTBOX_BEHAVIOUR_TAKE_ITEM:
            if (self->exchangeItemAction == PLAYER_IA_LETTER_TO_KAFEI) {
                scriptBranch = 1;
            }
            break;

        default:
            break;
    }
    return scriptBranch;
}

void FUN_003280e8(Actor* thisx, PlayState* play) {
    EnPst* self = (EnPst*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
