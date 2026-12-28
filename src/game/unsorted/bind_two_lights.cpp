/* armcc 5.04 b82 matched TU. */
/* FUN_001e996c (0x1E996C): calls FUN_001eeaa8 with 1 between its two last arguments. Written from the game's code; no
 * assert string names the file.
 * FUN_001eea9c (0x1EEA9C) does the same for Play_Draw. */
#include "global.h"

extern "C" {

void FUN_001e996c(void* lights, void* a, s32 b) {
    FUN_001eeaa8(lights, a, 1, b);
}

void FUN_001eea9c(void* lights, void* a, s32 b) {
    FUN_001eeaa8(lights, a, 1, b);
}
}
