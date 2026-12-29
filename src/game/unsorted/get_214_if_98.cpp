/* FUN_00198b5c (0x198B5C): how far a sound player's voice has got (Unk19416C, include/sound/player.h) while its byte at
 * +0x98 is set, else 0 (0x1391A8 and 0x1BFD84 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "sound/player.h"

extern "C" u32 FUN_00198b5c(Unk19416C* self) {
    if (self->unk_98) {
        return self->unk_124.unk_F0;
    }
    return 0;
}
