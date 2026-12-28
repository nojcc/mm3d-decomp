/* armcc 5.04 b82 matched TU. */
/* FUN_00126dbc (0x126DBC): whether the byte at +0x2E2 is neither 0 nor 1. Written from the game's code. */
#include "unk_singletons_656b44.h"

extern "C" {
bool FUN_00126dbc(Unk63A044* self) {
    return self->unk_2E2 != 0 && self->unk_2E2 != 1;
}
}
