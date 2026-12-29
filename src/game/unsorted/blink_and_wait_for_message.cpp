/* armcc 5.04 b82 matched TU. */
/* FUN_002e7fa8 (0x2E7FA8): the Stalchild blinks and waits for its message. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Skb/z_en_skb.h"

extern "C" {

void FUN_002e7fa8(EnSkb* self, PlayState* play) {
    if (self->blinkTimer != 0) {
        self->blinkTimer--;
    }
    switch (Message_GetState(&play->msgCtx)) {
        case 0:
        case 1:
        case 2:
        case 4:
            break;
        case 3:
            if (play->gameplayFrames % 3 == 0) {
                self->blinkTimer = 2;
            }
            break;
        case 5:
            if (Message_ShouldAdvance(play)) {
                Message_StartTextbox(play, 0x13F7, &self->actor);
                if (self->unk_FD6 == 2) {
                    ChangeAnimationByInfoInline(&self->skelAnime, D_00683330, 11);
                }
            }
            break;
        case 6:
            if (Message_ShouldAdvance(play)) {
                self->actionFunc = func_80995244;
            }
            break;
    }
}
}
