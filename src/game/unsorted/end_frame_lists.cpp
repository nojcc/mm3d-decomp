/* armcc 5.04 b82 matched TU. */
/* FUN_00131970 (0x131970): ends the frame's command list, and swaps the two lists. Written from the game's code. */
#include "grezzo/class_0063ba7c.h"

extern "C" {

void FUN_00131970(Unk131970* self) {
    u32 size;

    FUN_001486e4();
    FUN_00136c28(0x202, &size);
    self->longest = self->longest >= size ? self->longest : size;
    nngxBindCmdlist(self->lists[1 - self->current]);
    FUN_001366b4();
    FUN_00148a14();
    FUN_00136b5c();
    nngxBindCmdlist(self->lists[self->current]);
}
}
