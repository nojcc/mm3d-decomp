/* armcc 5.04 b82 matched TU. */
/* FUN_005e6638 (0x5E6638): stores its second argument in the halfword D_006A3A1E. Written from the game's code. */
#include "global.h"

extern "C" {

extern s16 D_006A3A1E;

void FUN_005e6638(void* arg0, s16 value) {
    D_006A3A1E = value;
}
}
