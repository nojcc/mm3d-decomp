/* FUN_00146360 (0x146360): the movie player's byte at +8, read inside its critical section at +0x17C (0x134788 and
 * 0x1348CC call it with what FUN_00158ae0 returns). The enter and leave calls are written out: the game computes the
 * section's address for each. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "grezzo/movie_player.h"
#include "grezzo/os_scoped_lock.h"

extern "C" u8 FUN_00146360(MoviePlayer* self) {
    u8 value;

    FUN_00192be0(&self->lock);
    value = self->unk_008;
    FUN_00192c40(&self->lock);
    return value;
}
