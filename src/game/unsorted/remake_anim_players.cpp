/* armcc 5.04 b82 matched TU. */
/* FUN_0017d710 (0x17D710): makes the list's players anew with this many. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0017d710(AnimPlayerList* self, s32 count) {
    delete[] self->players;
    self->players = NULL;
    self->count = 0;
    if (count != 0) {
        self->players = new AnimPlayer[count];
        self->count = count;
    }
}
}
