/* armcc 5.04 b82 matched TU. */
/* FUN_00384274 (0x384274): sets the byte at +0x10FD2 when no message is open or the open one waits. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_00384274(void* self, PlayState* play) {
    if (play->msgCtx.bombersNotebookEventQueueCount == 0) {
        if (play->msgCtx.msgMode == 0) {
            play->unk_10FD2 = 1;
        } else if (Message_GetState(&play->msgCtx) == 6 || Message_GetState(&play->msgCtx) == 5) {
            play->unk_10FD2 = 1;
        }
    }
}
}
