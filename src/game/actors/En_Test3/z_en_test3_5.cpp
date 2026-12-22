/* armcc 5.04 b82 matched TU. */
/* EnTest3_HandleTalk_Wait (0x389494): mm's EnTest3_HandleTalk_Wait: when its timer is out, shows the message of its
 * speak data. Written from the game's code. */
#include "game/actors/En_Test3/z_en_test3.h"

extern "C" {

s32 EnTest3_HandleTalk_Wait(EnTest3* self, PlayState* play) {
    if (DECR(self->talkTimer) == 0) {
        Message_StartTextbox(play, self->speakData->textId, NULL);
        return true;
    }
    return false;
}
}
