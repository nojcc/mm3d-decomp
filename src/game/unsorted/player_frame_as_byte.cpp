/* armcc 5.04 b82 matched TU. */
/* FUN_006122e0 (0x6122E0): the frame of an item icon's color player as a byte. Written from the game's code. */
#include "global.h"

extern "C" {

u8 FUN_006122e0(ItemIcon* self) {
    return self->colorPlayer->frame;
}
}
