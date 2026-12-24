/* armcc 5.04 b82 matched TU. */
/* FUN_0061a2bc (0x61A2BC): constructs D_006B0914, a holder of a pointer, around D_006A4088. The game runs it among the
 * static initialisers, so it is written as the placement new of an object whose constructor stores the pointer. Written
 * from the game's code. */
#include "global.h"
#include "unk_pointer_holders.h"
#include <new>

extern "C" {

void FUN_0061a2bc(void) {
    new (&D_006B0914) Unk006B0914(&D_006A4088);
}
}
