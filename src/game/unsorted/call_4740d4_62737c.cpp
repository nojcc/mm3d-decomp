/* armcc 5.04 b82 matched TU. */
/* FUN_00493d28 (0x493D28): calls FUN_004740d4 with its argument, 0 and D_0062737C. Written from the game's code. */
#include "global.h"

extern "C" {

extern char D_0062737C;
void FUN_004740d4(void* arg0, s32 arg1, void* arg2); // 0x4740D4

void FUN_00493d28(void* arg0) {
    FUN_004740d4(arg0, 0, &D_0062737C);
}
}
