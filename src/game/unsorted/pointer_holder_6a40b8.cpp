/* armcc 5.04 b82 matched TU. */
/* FUN_0061a940 (0x61A940): constructs D_006A40B8, a holder of a pointer, around D_006A4088. The game runs it among the
 * static initialisers, so it is written as the placement new of an object whose constructor stores the pointer. Written
 * from the game's code. */
#include "global.h"
#include "unk_pointer_holders.h"
#include <new>

extern "C" {

void FUN_0061a940(void) {
    new (&D_006A40B8) Unk006A40B8(&D_006A4088);
}
}
