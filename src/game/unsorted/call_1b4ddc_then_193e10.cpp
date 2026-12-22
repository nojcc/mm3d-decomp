/* armcc 5.04 b82 matched TU. */
/* FUN_00193dec (0x193DEC): calls FUN_001b4ddc with its first argument and +0x10C of its second, then FUN_00193e10 with
 * its second and first. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001b4ddc(void* a, void* b);       // 0x1B4DDC
void FUN_00193e10(char* self, void* arg1); // 0x193E10

void FUN_00193dec(void* a, char* b) {
    FUN_001b4ddc(a, b + 0x10C);
    FUN_00193e10(b, a);
}
}
