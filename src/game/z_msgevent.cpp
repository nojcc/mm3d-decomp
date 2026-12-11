/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_msgevent.c. Function bodies unchanged, except that gSaveContext is gCommonData, and: - MsgEvent_CheckItem:
 * MM3D reads the inventory through func_001F3D5C where mm has the INV_CONTENT macro. - MsgEvent_CheckBeforeTime: mm
 * tests `time >= now`; MM3D tests `now <= time`. MsgEvent_RunScript drops mm's empty sREG(95) debug checks. */
#include "global.h"

extern "C" {

s32 MsgEvent_CheckWeekEventReg(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckWeekEventReg* cmd = (MsgScriptCmdCheckWeekEventReg*)*script;
    u16 flag = SCRIPT_PACK_16(cmd->flagByte, cmd->flagMask);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (CHECK_WEEKEVENTREG(flag)) {
        *script += skip;
    }
    return false;
}

s32 FUN_004eee24(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Player* player = GET_PLAYER(play);
    MsgScriptCmdCheckGoron* cmd = (MsgScriptCmdCheckGoron*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (player->transformation == PLAYER_FORM_GORON) {
        *script += skip;
    }
    return false;
}

s32 FUN_004e7da8(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Player* player = GET_PLAYER(play);
    MsgScriptCmdCheckZora* cmd = (MsgScriptCmdCheckZora*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (player->transformation == PLAYER_FORM_ZORA) {
        *script += skip;
    }
    return false;
}

s32 FUN_004e7d78(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Player* player = GET_PLAYER(play);
    MsgScriptCmdCheckDeku* cmd = (MsgScriptCmdCheckDeku*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (player->transformation == PLAYER_FORM_DEKU) {
        *script += skip;
    }
    return false;
}

s32 FUN_004eedf4(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Player* player = GET_PLAYER(play);
    MsgScriptCmdCheckHuman* cmd = (MsgScriptCmdCheckHuman*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (player->transformation == PLAYER_FORM_HUMAN) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckRupees(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckRupees* cmd = (MsgScriptCmdCheckRupees*)*script;
    s16 rupees = SCRIPT_PACK_16(cmd->rupeesH, cmd->rupeesL);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (gCommonData.save.rupees >= rupees) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckCallback(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckCallback* cmd = (MsgScriptCmdCheckCallback*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if ((callback == NULL) || (callback(actor, play) != 0)) {
        *script += skip;
    } else {
        return true;
    }
    return false;
}

s32 MsgEvent_BeginText(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdBeginText* cmd = (MsgScriptCmdBeginText*)*script;

    Message_StartTextbox(play, SCRIPT_PACK_16(cmd->textIdH, cmd->textIdL), NULL);
    return false;
}

s32 MsgEvent_ContinueText(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdContinueText* cmd = (MsgScriptCmdContinueText*)*script;

    Message_ContinueTextbox(play, SCRIPT_PACK_16(cmd->textIdH, cmd->textIdL));
    return false;
}

s32 MsgEvent_Done(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    *endScript = true;
    return true;
}

s32 MsgEvent_SetWeekEventReg(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdSetWeekEventReg* cmd = (MsgScriptCmdSetWeekEventReg*)*script;
    u16 flag = SCRIPT_PACK_16(cmd->flagByte, cmd->flagMask);

    SET_WEEKEVENTREG(flag);
    return false;
}

s32 MsgEvent_CloseText(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Message_CloseTextbox(play);
    return false;
}

s32 MsgEvent_SetCollectible(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdSetCollectible* cmd = (MsgScriptCmdSetCollectible*)*script;
    s32 flag = SCRIPT_PACK_16(cmd->flagH, cmd->flagL);

    if (!Flags_GetCollectible(play, flag)) {
        Flags_SetCollectible(play, flag);
    }
    actor->parent = NULL;
    return false;
}

s32 MsgEvent_ChangeRupees(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdChangeRupees* cmd = (MsgScriptCmdChangeRupees*)*script;
    s16 rupees = SCRIPT_PACK_16(cmd->rupeesH, cmd->rupeesL);

    Rupees_ChangeBy(rupees);
    return false;
}

s32 MsgEvent_UnsetAutotalk(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    actor->flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    return false;
}

s32 MsgEvent_FocusToChild(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    if (actor->child != NULL) {
        Actor_ChangeFocus(actor, play, actor->child);
    }
    return false;
}

s32 MsgEvent_FocusToSelf(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    if (actor->child != NULL) {
        Actor_ChangeFocus(actor->child, play, actor);
    }
    return false;
}

s32 MsgEvent_Jump(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdJump* cmd = (MsgScriptCmdJump*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    *script += skip;
    return false;
}

s32 MsgEvent_CheckQuestItem(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckQuestItem* cmd = (MsgScriptCmdCheckQuestItem*)*script;
    u16 questItem = SCRIPT_PACK_16(cmd->questItemH, cmd->questItemL);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (CHECK_QUEST_ITEM(questItem)) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckEventInf(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckEventInf* cmd = (MsgScriptCmdCheckEventInf*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (gCommonData.save.eventInf[cmd->flagByte] & cmd->flagMask) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_SetEventInf(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdSetEventInf* cmd = (MsgScriptCmdSetEventInf*)*script;

    gCommonData.save.eventInf[cmd->flagByte] |= cmd->flagMask;
    return false;
}

s32 MsgEvent_UnsetEventInf(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdUnsetEventInf* cmd = (MsgScriptCmdUnsetEventInf*)*script;

    gCommonData.save.eventInf[cmd->flagByte] &= cmd->flagMask ^ 0xFF;
    return false;
}

s32 MsgEvent_CheckHasSong(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckHasSong* cmd = (MsgScriptCmdCheckHasSong*)*script;
    u16 song = SCRIPT_PACK_16(cmd->songH, cmd->songL);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (CHECK_QUEST_ITEM(QUEST_SONG_FIRST + song)) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckWornMask(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckWornMask* cmd = (MsgScriptCmdCheckWornMask*)*script;
    s32 mask = SCRIPT_PACK_16(cmd->maskH, cmd->maskL);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (Player_GetMask(play) == mask) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckBeforeTime(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckBeforeTime* cmd = (MsgScriptCmdCheckBeforeTime*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);
    f32 f;
    u16 time;
    u16 now;

    SCRIPT_CALC_TIME(cmd->hr, cmd->min, time, f);
    now = SCRIPT_TIME_NOW;

    if (now <= time) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckSwitchFlag(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckSwitchFlag* cmd = (MsgScriptCmdCheckSwitchFlag*)*script;
    s16 flag = SCRIPT_PACK_16(cmd->flagH, cmd->flagL);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (Flags_GetSwitch(play, flag)) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_SetSwitchFlag(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdSetSwitchFlag* cmd = (MsgScriptCmdSetSwitchFlag*)*script;
    s16 flag = SCRIPT_PACK_16(cmd->flagH, cmd->flagL);

    Flags_SetSwitch(play, flag);
    return false;
}

s32 MsgEvent_CheckOnDay(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckOnDay* cmd = (MsgScriptCmdCheckOnDay*)*script;
    s16 day = SCRIPT_PACK_16(cmd->dayH, cmd->dayL);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (gCommonData.save.day == day) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckCallbackContinue(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback,
                                   s32* endScript) {
    MsgScriptCmdCheckCallbackContinue* cmd = (MsgScriptCmdCheckCallbackContinue*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if ((callback != NULL) && (callback(actor, play) != 0)) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckHasPowderKeg(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckHasPowderKeg* cmd = (MsgScriptCmdCheckHasPowderKeg*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if ((Inventory_GetAmmo(ITEM_POWDER_KEG) != 0) || (play->actorCtx.flags & ACTORCTX_FLAG_0)) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_CheckCallbackMulti(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback,
                                s32* endScript) {
    MsgScriptCmdCheckCallbackMulti* cmd = (MsgScriptCmdCheckCallbackMulti*)*script;
    s32 ret = 1;
    s16 skip;

    if (callback != NULL) {
        ret = callback(actor, play);
    }
    switch (ret) {
        case 3:
            skip = SCRIPT_PACK_16(cmd->offset3H, cmd->offset3L);
            break;

        case 2:
            skip = SCRIPT_PACK_16(cmd->offset2H, cmd->offset2L);
            break;

        case 1:
            skip = SCRIPT_PACK_16(cmd->offset1H, cmd->offset1L);
            break;

        default:
            return true;
    }
    *script += skip;
    return false;
}

s32 MsgEvent_PlayerTalk(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Player* player = GET_PLAYER(play);
    MsgScriptCmdPlayerTalk* cmd = (MsgScriptCmdPlayerTalk*)*script;
    u16 textId = SCRIPT_PACK_16(cmd->textIdH, cmd->textIdL);

    player->actor.textId = textId;
    Message_CloseTextbox(play);
    return false;
}

s32 MsgEvent_NotebookEvent(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdBombersNotebook* cmd = (MsgScriptCmdBombersNotebook*)*script;
    u16 event = SCRIPT_PACK_16(cmd->eventH, cmd->eventL);

    Message_BombersNotebookQueueEvent(play, event, -1);
    return false;
}

s32 MsgEvent_Jump3(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdJump3* cmd = (MsgScriptCmdJump3*)*script;
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    *script += skip;
    *script += 3;
    return true;
}

s32 FUN_003866e8(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Audio_PlaySfx_MessageDecide();
    return false;
}

s32 FUN_0034594c(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Audio_PlaySfx_MessageCancel();
    return false;
}

s32 MsgEvent_PlayError(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    Audio_PlaySfx(NA_SE_SY_ERROR);
    return false;
}

s32 MsgEvent_CheckDay(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckDay* cmd = (MsgScriptCmdCheckDay*)*script;
    s16 skip = 0;

    switch (gCommonData.save.day) {
        case 1:
            if (!gCommonData.save.isNight) {
                skip = SCRIPT_PACK_16(cmd->offsetDay1H, cmd->offsetDay1L);
            } else {
                skip = SCRIPT_PACK_16(cmd->offsetNight1H, cmd->offsetNight1L);
            }
            break;

        case 2:
            if (!gCommonData.save.isNight) {
                skip = SCRIPT_PACK_16(cmd->offsetDay2H, cmd->offsetDay2L);
            } else {
                skip = SCRIPT_PACK_16(cmd->offsetNight2H, cmd->offsetNight2L);
            }
            break;

        case 3:
            if (!gCommonData.save.isNight) {
                skip = SCRIPT_PACK_16(cmd->offsetDay3H, cmd->offsetDay3L);
            } else {
                skip = SCRIPT_PACK_16(cmd->offsetNight3H, cmd->offsetNight3L);
            }
            break;

        default:
            break;
    }
    *script += skip;
    return false;
}

s32 MsgEvent_AwaitTextJump(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdAwaitTextJump* cmd = (MsgScriptCmdAwaitTextJump*)*script;
    s16 skip;

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
            if (!Message_ShouldAdvance(play)) {
                return true;
            }
            FALLTHROUGH;
        case TEXT_STATE_CLOSING:
            skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);
            break;

        default:
            return true;
    }
    *script += skip;
    return false;
}

s32 FUN_004184f0(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
            if (!Message_ShouldAdvance(play)) {
                return true;
            }
            break;

        case TEXT_STATE_CLOSING:
            break;

        default:
            return true;
    }
    return false;
}

s32 MsgEvent_AwaitTextEnd(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    s32 state = Message_GetState(&play->msgCtx);

    *endScript = false;

    switch (state) {
        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
            if (!Message_ShouldAdvance(play)) {
                break;
            }
            FALLTHROUGH;
        case TEXT_STATE_CLOSING:
            *endScript = true;
            break;

        default:
            return true;
    }
    return true;
}

s32 MsgEvent_CheckItem(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    MsgScriptCmdCheckItem* cmd = (MsgScriptCmdCheckItem*)*script;
    u16 item = SCRIPT_PACK_16(cmd->itemH, cmd->itemL);
    s16 skip = SCRIPT_PACK_16(cmd->offsetH, cmd->offsetL);

    if (func_001F3D5C(item) == item) {
        *script += skip;
    }
    return false;
}

s32 MsgEvent_AwaitTextDone(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CLOSING:
            break;

        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
            if (!Message_ShouldAdvance(play)) {
                return true;
            }
            FALLTHROUGH;
        case TEXT_STATE_DONE:
            if (!Message_ShouldAdvance(play)) {
                return true;
            }
            break;

        default:
            return true;
    }
    return false;
}

typedef s32 (*MsgScriptCmdHandler)(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback,
                                   s32* endScript);

extern MsgScriptCmdHandler sMsgScriptCmdHandlers[55]; // 0x689B08
extern u8 sMsgScriptCmdSizes[55];                     // 0x689BE4

#ifdef NON_MATCHING
// 3 words off: the handler table is its own address, where the game subtracts 0xDC from the size table, and
// &scriptDone is taken later than the game takes it.
s32 MsgEvent_RunScript(Actor* actor, PlayState* play, MsgScript* script, MsgScriptCallback callback, s32* pos) {
    u8* start = script;
    s32 scriptDone = false;
    s32 cmdLen = 0;
    u8 cmdId;
    s32 stop;

    script += *pos;
    do {
        script += cmdLen;
        cmdId = *script;
        if (cmdId < ARRAY_COUNT(sMsgScriptCmdSizes)) {
            cmdLen = sMsgScriptCmdSizes[cmdId];
        } else {
            cmdLen = -1;
        }
        stop = sMsgScriptCmdHandlers[cmdId](actor, play, &script, callback, &scriptDone);
    } while (!stop);

    if (!scriptDone) {
        *pos = script - start;
    } else {
        *pos = 0;
    }
    return scriptDone;
}
#endif
}
