/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_message.c.
 * Function body unchanged; MessageContext is in include/z3Dmessage.h, the ocarina's values in
 * include/z3Docarina.h. func_80152CAC's last call falls through into AudioOcarina_SetPlaybackSong,
 * the function after it (armlink's --branchnop; compile.py does the same). Message_GetState asks the message
 * manager's window (MM3D's), whose state function follows it, so its tail call falls through the same way.
 * Message_DisplayOcarinaStaff is unchanged (NON_MATCHING: two registers swapped); its Message_DisplayOcarinaStaffImpl
 * is FUN_001bf0a4.
 * Message_StartTextbox: MM3D's Message_OpenText (FUN_001cec6c) takes the id by address, and the function then starts
 * the manager's window on the id (FUN_001ccddc), which mm does not.
 * Message_ShouldAdvance asks Message_GetState where mm reads msgCtx->textboxEndType (a choice box takes A alone), tests
 * the 3DS pad's A and B with CHECK_BTN_ANY (mm: A, B or C-up with CHECK_BTN_ALL) and returns the pressed bits
 * themselves, not a bool.
 * Message_ContinueTextbox: as Message_StartTextbox, with the window started with 0; mm's textbox colour, A button and
 * notebook position updates are not there. */
#include "global.h"

extern "C" {

void func_80152CAC(PlayState* play) {
    MessageContext* msgCtx = &play->msgCtx;

    if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_SONATA) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_MONKEY);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_HEALING) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_PIANO);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_SARIAS) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_TATL);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_EPONAS) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_FEMALE_VOICE);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_STORMS) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_DEFAULT);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_GORON_LULLABY) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_BABY_SINGING);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_GORON_LULLABY_INTRO) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_ELDER_GORON_DRUMS);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_OATH) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_TATL);
    } else if (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_ELEGY) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_IKANA_KING);
    } else {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_DEFAULT);
    }

    if ((msgCtx->ocarinaAction == OCARINA_ACTION_3B) || (msgCtx->ocarinaAction == OCARINA_ACTION_3C)) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_ELDER_GORON_DRUMS);
        AudioOcarina_SetPlaybackSong(OCARINA_SONG_GORON_LULLABY_INTRO + 1, 0x83);
        return;
    }
    if ((msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_FIRST_HALF) ||
        (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_EVAN_PART2_FIRST_HALF)) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_BASS_GUITAR);
        AudioOcarina_SetPlaybackSong(
            ((msgCtx->ocarinaAction - OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_FIRST_HALF) + OCARINA_SONG_EVAN_PART1 + 1),
            0x84);
        return;
    }
    if ((msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_SECOND_HALF) ||
        (msgCtx->ocarinaAction == OCARINA_ACTION_DEMONSTRATE_EVAN_PART2_SECOND_HALF)) {
        AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_ZORA_GUITAR);
        AudioOcarina_SetPlaybackSong(
            ((msgCtx->ocarinaAction - OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_SECOND_HALF) + OCARINA_SONG_EVAN_PART1 + 1),
            0x44);
        return;
    }
    AudioOcarina_SetPlaybackSong((msgCtx->ocarinaAction - OCARINA_ACTION_FREE_PLAY), 2);
}

u8 Message_GetState(MessageContext* msgCtx) {
    return FUN_001c4e2c(MessageMgr_Get()->window, msgCtx);
}

s32 Message_ShouldAdvance(PlayState* play) {
    Input* controller = CONTROLLER1(&play->state);

    if (Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE) {
        if (CHECK_BTN_ANY(controller->buttonsPressed, PAD_A)) {
            Audio_PlaySfx(NA_SE_SY_MESSAGE_PASS);
        }
        return controller->buttonsPressed & PAD_A;
    } else {
        if (CHECK_BTN_ANY(controller->buttonsPressed, PAD_A | PAD_B)) {
            Audio_PlaySfx(NA_SE_SY_MESSAGE_PASS);
        }
        return controller->buttonsPressed & (PAD_A | PAD_B);
    }
}

#ifdef NON_MATCHING
// armcc swaps r2 and r3: the game loads the offset into r2 and the zero into r3.
void Message_DisplayOcarinaStaff(PlayState* play, u16 ocarinaAction) {
    play->msgCtx.blockSunsSong = false;
    FUN_001bf0a4(play, ocarinaAction);
}
#endif

void Message_StartTextbox(PlayState* play, u16 textId, Actor* actor) {
    MessageContext* msgCtx = &play->msgCtx;

    msgCtx->ocarinaAction = 0xFFFF;
    FUN_001cec6c(play, &textId);
    msgCtx->talkActor = actor;
    msgCtx->msgMode = MSGMODE_TEXT_START;
    msgCtx->stateTimer = 0;
    msgCtx->textDelayTimer = 0;
    play->msgCtx.ocarinaMode = OCARINA_MODE_NONE;
    FUN_001ccddc(MessageMgr_Get()->window, textId, 1);
}

void Message_ContinueTextbox(PlayState* play, u16 textId) {
    MessageContext* msgCtx = &play->msgCtx;

    msgCtx->msgLength = 0;
    FUN_001cec6c(play, &textId);
    msgCtx->msgMode = MSGMODE_TEXT_CONTINUING;
    msgCtx->stateTimer = 8;
    msgCtx->textDelayTimer = 0;
    FUN_001ccddc(MessageMgr_Get()->window, textId, 0);
}

#ifdef NON_MATCHING
// 9 words off. MM3D's: the manager's window closes (FUN_001d17fc), with a sound unless the window is busy
// (FUN_001df924), in state 13, 15 or 7, or showing message 0xF8. The game tests the three states in one chain of
// compares and then the rest predicated; armcc ends the chain at 15 and predicates the test of 7 with the byte load.
void Message_CloseTextbox(PlayState* play) {
    MessageWindow* window = MessageMgr_Get()->window;

    if (!FUN_001df924(window) && (window->msgLength != 13) && (window->msgLength != 15) && (window->msgLength != 7) &&
        window->unk_43B && (window->textId != 0xF8)) {
        Audio_PlaySfx_2(NA_SE_SY_MESSAGE_END);
    }
    FUN_001d17fc(window, 1);
}
#endif

#ifdef NON_MATCHING
extern u16 gBombersNotebookWeekEventFlags[];

// 7 words off: the game loads the flag table's address and the quest bit in the other order, swapping r3 and ip.
// MM3D queues a u16 event in both branches (mm queues a MET event only with the notebook) and keeps arg2.
void Message_BombersNotebookQueueEvent(PlayState* play, u16 event, s16 arg2) {
    MessageContext* msgCtx = &play->msgCtx;

    if (CHECK_QUEST_ITEM(QUEST_BOMBERS_NOTEBOOK)) {
        if (CHECK_WEEKEVENTREG(gBombersNotebookWeekEventFlags[event])) {
            return;
        }
    } else if (CHECK_WEEKEVENTREG(gBombersNotebookWeekEventFlags[event])) {
        return;
    }
    msgCtx->bombersNotebookEventQueue[msgCtx->bombersNotebookEventQueueCount] = event;
    msgCtx->bombersNotebookEventQueueCount++;
    if (arg2 != -1) {
        msgCtx->unk_3E2 = arg2;
    }
}
#endif
}
