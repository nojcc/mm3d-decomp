/* armcc 5.04 b82 matched TU. */
/* FUN_001058fc (0x1058FC): the word at 0x1FF80040 of the shared configuration page. The code that sizes the heap
 * (0x10433C) calls it. Written from the game's code. */
#include "global.h"

extern "C" {
u32 FUN_001058fc(void) {
    return *(u32*)0x1FF80040;
}
}
