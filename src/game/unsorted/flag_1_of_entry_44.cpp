/* armcc 5.04 b82 matched TU. */
/* FUN_0015aca0 (0x15ACA0): bit 1 of the flags of an entry of the class at vtable 0x63C7E4. 0x143EF4 hides a widget
 * with it. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c7e4.h"

extern "C" {

bool FUN_0015aca0(Unk63C7E4* self, s32 index) {
    return self->entries[index].unk_14_1;
}
}
