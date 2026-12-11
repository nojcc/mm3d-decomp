/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument
 * MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). EnTimeTag_Diary_Cutscene
 * (NON_MATCHING) reads mm's msgCtx.currentTextId with Message_GetCurrentTextId. EnTimeTag_KickOut_WaitForTime adds a
 * check before the kick-out: text 6 does nothing once weekEventReg 86 & 1 is set, or at 15:00 on day 3; mm's
 * Play_InCsMode test is nested under it. EnTimeTag_RooftopOath_Cutscene turns the moon-crash timer off and, with all
 * four remains, sets week-event flag 25/0x02. */
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

void EnTimeTag_SoaringEngraving_StartCutscene(EnTimeTag* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->actor.csId, 1);
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        self->actionFunc = EnTimeTag_SoaringEngraving_GetSong;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}

void FUN_00384ffc(EnTimeTag* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->actionFunc = EnTimeTag_SoaringEngraving_Wait;
    }
}
void EnTimeTag_SoaringEngraving_Wait(EnTimeTag* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->actor.textId == 0) {
            self->actionFunc = EnTimeTag_SoaringEngraving_StartCutscene;
        } else {
            self->actionFunc = FUN_00384ffc;
        }
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
               (Flags_GetSwitch(play, TIMETAG_SOARING_GET_SWITCH_FLAG(&self->actor)) ||
                CHECK_QUEST_ITEM(QUEST_SONG_SOARING))) {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}

#ifdef NON_MATCHING
// 15 words off, registers only: the game keeps the text id in r1 and the 0x122A literal in r2 for the switch (armcc:
// r0 and r1), compares the current cutscene id with csId in r0/r1 and stops with r1, and stores the song with r1.
// csId == GetCurrentCsId() and a local u16 textId give the same.
void EnTimeTag_Diary_Cutscene(EnTimeTag* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x101C: // Lulu diary part 1
                    case 0x101D: // Lulu diary part 2
                    case 0x101E: // Lulu diary part 3
                    case 0x122D: // Mikau diary part 2
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x101F: // Lulu diary part 4
                    case 0x122A: // Can not read Zora script
                    case 0x1230: // Mikau diary part 4
                        Message_CloseTextbox(play);
                        self->actionFunc = EnTimeTag_Diary_Wait;
                        if (CutsceneManager_GetCurrentCsId() == self->actor.csId) {
                            CutsceneManager_Stop(self->actor.csId);
                        }
                        break;

                    case 0x122B: // Mikau diary part 1
                        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_SECOND_HALF);
                        self->actionFunc = EnTimeTag_Diary_TeachEvanSongSnippets;
                        TIMETAG_DIARY_SONG(&self->actor) = TIMETAG_DIARY_SONG_EVAN_PART1;
                        break;

                    case 0x122E: // Mikau diary part 3
                        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_DEMONSTRATE_EVAN_PART2_SECOND_HALF);
                        self->actionFunc = EnTimeTag_Diary_TeachEvanSongSnippets;
                        TIMETAG_DIARY_SONG(&self->actor) = TIMETAG_DIARY_SONG_EVAN_PART2;
                        break;

                    default:
                        break;
                }
            }
            break;

        case TEXT_STATE_CLOSING:
            self->actionFunc = EnTimeTag_Diary_Wait;
            break;
    }

    if (TIMETAG_DIARY_TIMER(&self->actor) != 0) {
        if (self->actor.csId == CS_ID_NONE) {
            TIMETAG_DIARY_TIMER(&self->actor) = 0;
        } else if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->actor.csId, 1);
        } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_Start(self->actor.csId, &self->actor);
            TIMETAG_DIARY_TIMER(&self->actor) = 0;
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }
}
#endif

void EnTimeTag_KickOut_WaitForTime(EnTimeTag* self, PlayState* play) {
    s16 hour;
    s16 minute;

    if ((play->sceneNum == SCENE_YADOYA) && (func_001F3D5C(ITEM_ROOM_KEY) == ITEM_ROOM_KEY)) {
        // Having the room key allows you to stay in Stock Pot Inn
        return;
    }

    hour = TIME_TO_HOURS_F(CURRENT_TIME);
    minute = (s32)TIME_TO_MINUTES_F(CURRENT_TIME) % 60;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED)) {
            self->actionFunc = EnTimeTag_KickOut_WaitForTrigger;
        } else if ((hour == TIMETAG_KICKOUT_HOUR(&self->actor)) && (minute == TIMETAG_KICKOUT_MINUTE(&self->actor))) {
            SET_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED);
        }
    } else if ((hour == TIMETAG_KICKOUT_HOUR(&self->actor)) && (minute == TIMETAG_KICKOUT_MINUTE(&self->actor))) {
        if ((TIMETAG_KICKOUT_GET_TEXT(&self->actor) == 6) &&
            (CHECK_WEEKEVENTREG(WEEKEVENTREG_86_01) ||
             ((hour == 15) && (minute == 0) && (gCommonData.save.day == 3)))) {
            return;
        }
        if (!Play_InCsMode(play)) {
            Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
            Message_StartTextbox(play, 0x1883 + TIMETAG_KICKOUT_GET_TEXT(&self->actor), NULL);
            self->actionFunc = EnTimeTag_KickOut_Transition;
        }
    }
}

void EnTimeTag_RooftopOath_Cutscene(EnTimeTag* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = EnTimeTag_RooftopOath_DoNothing;
        gCommonData.timerStates[TIMER_ID_MOON_CRASH] = TIMER_STATE_OFF;
        if (CHECK_QUEST_ITEM(QUEST_REMAINS_ODOLWA) && CHECK_QUEST_ITEM(QUEST_REMAINS_GOHT) &&
            CHECK_QUEST_ITEM(QUEST_REMAINS_GYORG) && CHECK_QUEST_ITEM(QUEST_REMAINS_TWINMOLD)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_25_02);
        }
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
