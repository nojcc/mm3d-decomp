/* armcc 5.04 b82 matched TU. */
/* FUN_006122f8 (0x6122F8): whether an item icon's count shows. Written from the game's code. */
#include "global.h"

extern "C" {

u32 FUN_006122f8(ItemIcon* self) {
    return self->count->place.flags & UI_WIDGET_VISIBLE;
}
}
