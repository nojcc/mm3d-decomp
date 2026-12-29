/* armcc 5.04 b82 matched TU. */
/* FUN_00161148 (0x161148): frees the blocks an entry of PlayState's array at +0x11008 holds, and clears its flags.
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_60a214.h"

extern "C" {

void FUN_00161148(Unk60A214* self) {
    if (self->unk_24C4 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_24C4);
        self->unk_24C4 = NULL;
    }
    if (self->unk_24C0 != NULL) {
        self->unk_24C0->~Unk1D7194();
        FUN_001dace8(D_0072F7F0, self->unk_24C0);
        self->unk_24C0 = NULL;
    }
    if (self->unk_24C8 != NULL) {
        FUN_001c4514(self->unk_24C8);
        FUN_001dace8(D_0072F7F0, self->unk_24C8);
        self->unk_24C8 = NULL;
    }
    if (self->unk_24CC != NULL) {
        FUN_001dace8(D_0072F7F0, self->unk_24CC);
        self->unk_24CC = NULL;
    }
    if (self->unk_24D0 != NULL) {
        FUN_001dace8(D_0072F7F0, self->unk_24D0);
        self->unk_24D0 = NULL;
    }
    if (self->unk_24D4 != NULL) {
        FUN_001dace8(D_0072F7F0, self->unk_24D4);
        self->unk_24D4 = NULL;
    }
    if (self->unk_24D8 != NULL) {
        FUN_001dace8(D_0072F7F0, self->unk_24D8);
        self->unk_24D8 = NULL;
    }
    if (self->unk_24DC != NULL) {
        FUN_001dace8(D_0072F7F0, self->unk_24DC);
        self->unk_24DC = NULL;
    }
    self->unk_2593 = 0;
}
}
