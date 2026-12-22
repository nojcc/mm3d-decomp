/* armcc 5.04 b82 matched TU. */
/* FUN_002d6c64 (0x2D6C64): closes the message once it is done and leaves by the exit 0xA810. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_002d6c64(Actor* actor, PlayState* play) {
    u8 state = Message_GetState(&play->msgCtx);
    actor->speed = 0.0f;
    if (state == TEXT_STATE_EVENT && Message_ShouldAdvance(play)) {
        play->nextEntrance = 0xA810;
        play->transitionType = 3;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = 3;
        play->transitionTrigger = 20;
    }
}
}
