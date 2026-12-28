/* armcc 5.04 b82 matched TU. */
/* FUN_00135f04 (0x135F04): returns 0 when the Ocarina screen has no playLayout, and otherwise what FUN_00143764
 * returns for it with bit 0 flipped. Written from the game's code. */
#include "global.h"
#include "z3Dui.h"
#include "grezzo/class_0063c328.h"

extern "C" {

s32 FUN_00135f04(OcarinaScreen* self) {
    if (self->playLayout == NULL) {
        return 0;
    }
    return FUN_00143764((Unk63C328*)self->playLayout) ^ 1;
}
}
