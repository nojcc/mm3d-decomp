/* armcc 5.04 b82 matched TU. */
/* FUN_00141408 (0x141408): stores D_0063BE00 in the first word of FUN_001563c0's object and clears its byte at
 * +0x18C. FUN_00223d74 (0x223D74): stores D_0063A4D8 in the first word of FUN_0022904c's object and clears its words
 * at +0x8C to +0x94 and +0x9C. Written from the game's code. */
#include "global.h"

extern "C" {

void* FUN_001563c0(void); // 0x1563C0
extern char D_0063BE00;

void FUN_00141408(void) {
    u8* result = (u8*)FUN_001563c0();

    *(void**)result = &D_0063BE00;
    result[0x18C] = 0;
}

void* FUN_0022904c(void); // 0x22904C
extern char D_0063A4D8;

void FUN_00223d74(void) {
    u8* result = (u8*)FUN_0022904c();

    *(u32*)(result + 0x8C) = 0;
    *(void**)result = &D_0063A4D8;
    *(u32*)(result + 0x90) = 0;
    *(u32*)(result + 0x94) = 0;
    *(u32*)(result + 0x9C) = 0;
}
}
