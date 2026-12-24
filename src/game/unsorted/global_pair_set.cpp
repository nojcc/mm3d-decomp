/* armcc 5.04 b82 matched TU. */
/* FUN_00132b1c (0x132B1C): stores its argument in the word at D_006A41C4+0x4 and clears the byte at +0x0 (the getters
 * FUN_00132b0c and the signed-byte load in unsorted/global_*_loads.cpp read the two; callers include
 * Graph_RunBoundCmdlist). Written from the game's code: no zeldaret counterpart. No assert string names the file, so
 * the name is a placeholder. */
#include "global.h"
#include "unk_6a41c4.h"

extern "C" {

void FUN_00132b1c(u32 value) {
    D_006A41C4.unk_4 = value;
    D_006A41C4.unk_0 = 0;
}
}
