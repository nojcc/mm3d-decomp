/* armcc 5.04 b82 matched TU. */
/* FUN_001ada10 (0x1ADA10): frees up to a number of the slots marked 0xFF. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001ada10(void* arg0, s32 max) {
    s16 i;
    s16 count = 0;

    i = 0;
    while (true) {
        if (i >= 12) {
            break;
        }
        if (D_0079C518[i].unk_00 == 0xFF) {
            count++;
            D_0079C518[i].unk_00 = 0;
            if (max <= count) {
                break;
            }
        }
        i++;
    }
}
}
