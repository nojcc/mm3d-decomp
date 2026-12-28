/* armcc 5.04 b82 matched TU. */
/* FUN_0059dc40 (0x59DC40): sets +0x24E0 of an entry of PlayState's array at +0x11008 (include/unk_60a214.h). Written
 * from the game's code. */
#include "global.h"
#include "unk_60a214.h"

void FUN_0059dc40(Unk60A214* self, const void* value) {
    self->unk_24E0 = value;
}
