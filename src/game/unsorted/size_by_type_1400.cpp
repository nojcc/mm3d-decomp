/* armcc 5.04 b82 matched TU. */
/* FUN_005ec808 (0x5EC808): its first argument times 1 for 0x1400 and 0x1401, times 2 for 0x1402 and 0x1403, times 4 for
 * 0x1406, else 0. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_005ec808(s32 value, s32 type) {
    if (type == 0x1400 || type == 0x1401) {
        return value;
    }
    if (type == 0x1403 || type == 0x1402) {
        return value * 2;
    }
    if (type == 0x1406) {
        return value * 4;
    }
    return 0;
}
}
