/* armcc 5.04 b82 matched TU. */
/* FUN_0014e9d4 (0x14E9D4), which Game_Loop calls twice: FUN_00110384 runs only while the byte D_00656B64 is set.
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

extern "C" {

extern u8 D_00656B64;
void FUN_00110384(void); // 0x110384

void FUN_0014e9d4(void) {
    if (D_00656B64) {
        FUN_00110384();
    }
}
}
