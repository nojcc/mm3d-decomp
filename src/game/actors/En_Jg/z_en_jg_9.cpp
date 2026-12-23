/* armcc 5.04 b82 matched TU. */
/* FUN_0039c330 (0x39C330): closes the message once it is read and goes on with EnJg_FrozenIdle, and forgets the ice
 * when it is gone. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

void FUN_0039c330(EnJg* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == 6 && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->actionFunc = EnJg_FrozenIdle;
    }
    if (self->icePoly == NULL || self->icePoly->update == NULL) {
        self->icePoly = NULL;
    }
}
}
