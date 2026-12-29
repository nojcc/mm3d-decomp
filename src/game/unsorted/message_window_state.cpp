/* armcc 5.04 b82 matched TU. */
/* FUN_001c4e2c (0x1C4E2C): the message window's TEXT_STATE_*, which Message_GetState returns. Its first tests are those
 * of mm's Message_GetState (zeldaret/mm, CC0-1.0, commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_message.c); the rest goes by the window's own state, whose values have no names yet. Written from the
 * game's code; no assert string names the file. */
#include "global.h"

extern "C" {

u8 FUN_001c4e2c(MessageWindow* window, MessageContext* msgCtx) {
    if (window->msgLength == 0) {
        return TEXT_STATE_NONE;
    }
    if (window->msgMode == MSGMODE_SONG_DEMONSTRATION_DONE) {
        return TEXT_STATE_SONG_DEMO_DONE;
    }
    if (msgCtx->ocarinaMode == OCARINA_MODE_EVENT || window->msgMode == MSGMODE_37) {
        return TEXT_STATE_8;
    }
    if (window->msgMode == MSGMODE_OCARINA_AWAIT_INPUT) {
        return TEXT_STATE_9;
    }
    if (window->msgMode == MSGMODE_21 || window->msgMode == MSGMODE_3A) {
        return TEXT_STATE_11;
    }
    if (window->msgMode == MSGMODE_3D) {
        return TEXT_STATE_12;
    }
    if (window->msgMode == MSGMODE_40) {
        return TEXT_STATE_13;
    }
    if (window->msgMode <= MSGMODE_NONE) {
        switch (window->msgLength) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 6:
            case 14:
            case 15:
            case 16:
            case 17:
                break;
            case 7:
            case 8:
            case 12:
                return TEXT_STATE_EVENT;
            case 11:
                if (window->printer.state == 7 || window->printer.state == 8) {
                    return TEXT_STATE_INPUT_RUPEES;
                }
                if (window->printer.state == 9) {
                    return TEXT_STATE_INPUT_BOMBER_CODE;
                }
                if (window->printer.state == 10) {
                    return TEXT_STATE_INPUT_LOTTERY_CODE;
                }
                // fallthrough
            case 4:
            case 5:
                if (window->nextTextId != -1) {
                    return TEXT_STATE_NEXT;
                }
                if (window->unk_404 >= window->unk_408 - 1) {
                    return TEXT_STATE_DONE;
                }
                return TEXT_STATE_AWAITING_NEXT;
            case 9:
                return TEXT_STATE_CHOICE;
            case 10:
                return TEXT_STATE_PAUSE_MENU;
            case 13:
            case 18:
                if (msgCtx->bombersNotebookEventQueueCount == 0 && window->stateTimer <= 1) {
                    return TEXT_STATE_CLOSING;
                }
                break;
        }
    }
    return TEXT_STATE_FADING;
}
}
