/* armcc 5.04 b82 matched TU. */
/* FUN_00136274 (0x136274): whether the hint movie has a state, the byte at +0xC of FUN_00169074's object. Written from
 * the game's code. */
#include "grezzo/class_0063c7e4.h"

extern "C" {

bool FUN_00136274(Unk63C7E4* self) {
    return self->movie.state != 0;
}
}
