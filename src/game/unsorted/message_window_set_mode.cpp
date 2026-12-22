/* armcc 5.04 b82 matched TU. */
/* FUN_001ccdc4 (0x1CCDC4): stores the message mode in the window unless it is MSGMODE_TEXT_CLOSING, when it closes the
 * window with FUN_001d1800 instead. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001d1800(MessageWindow* window, s32 arg1); // 0x1D1800

void FUN_001ccdc4(MessageWindow* window, struct MessageContext* msgCtx, s32 msgMode) {
    if (msgMode != MSGMODE_TEXT_CLOSING) {
        window->msgMode = msgMode;
    } else {
        FUN_001d1800(window, 1);
    }
}
}
