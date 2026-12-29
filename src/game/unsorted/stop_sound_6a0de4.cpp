/* armcc 5.04 b82 matched TU. */
/* FUN_0014db3c (0x14DB3C): stops the handle's sound at once and sets the byte of D_006A0DE4, if it is the sound whose
 * id that holds. Written from the game's code. */
#include "global.h"
#include "sound/player.h"

extern "C" void FUN_0014db3c(SeqPlayerHandle* handle) {
    if ((handle->sound.owner != NULL ? handle->sound.owner->id : -1) == D_006A0DE4.id) {
        handle->Stop(0);
        D_006A0DE4.stopped = true;
    }
}
