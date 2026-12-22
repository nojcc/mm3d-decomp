/* armcc 5.04 b82 matched TU. */
/* FUN_001b16d0 (0x1B16D0): starts the exit to the entrance already set, with the setup 5 and no music. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_001b16d0(PlayState* play) {
    gCommonData.seqId = 0xFF;
    gCommonData.ambienceId = 0xFF;
    gCommonData.setup = 5;
    FUN_0018a728(0);
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = 2;
    play->unk_C535 = 0;
}
}
