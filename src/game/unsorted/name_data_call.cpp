/* armcc 5.04 b82 matched TU. */
/* FUN_00112d44 (0x112D44): calls FUN_0013c20c with the name "data:". Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0013c20c(const char* name); // 0x13C20C

void FUN_00112d44(void) {
    FUN_0013c20c("data:");
}
}
