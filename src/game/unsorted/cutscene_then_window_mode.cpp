/* armcc 5.04 b82 matched TU. */
/* FUN_0046d2b8 (0x46D2B8): starts the actor's cutscene and, when it starts, sets the message window's mode to 1 and the
 * action to FUN_002564c4. Written from the game's code. */
#include "game/actors/En_Az/z_en_az.h"

extern "C" {

void FUN_0046d2b8(EnAz* self) {
    if (SubS_StartCutscene(&self->actor, 0, -1, 0)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->actionFunc = FUN_002564c4;
    }
}
}
