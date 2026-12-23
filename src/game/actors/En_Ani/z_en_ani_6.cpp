/* armcc 5.04 b82 matched TU. */
/* FUN_003834fc (0x3834FC): goes back to EnAni_IdleInPain when the message 0x6DE closes. Written from the game's code.
 */
#include "global.h"
#include "game/actors/En_Ani/z_en_ani.h"

extern "C" {

void FUN_003834fc(EnAni* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Message_GetState(&play->msgCtx) == 2) {
        switch (Message_GetCurrentTextId()) {
            case 0x6DE:
                self->actionFunc = EnAni_IdleInPain;
                break;
        }
    }
}
}
