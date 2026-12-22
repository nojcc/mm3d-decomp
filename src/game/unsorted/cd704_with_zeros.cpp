/* armcc 5.04 b82 matched TU. */
/* FUN_001c5ba0 (0x1C5BA0): calls FUN_001cd704 with its first three arguments, 0, 0 and its fourth. Written from the
 * game's code. */
#include "global.h"

extern "C" {

s32 FUN_001cd704(void* a, void* b, void* c, s32 d, s32 e, void* f); // 0x1CD704

s32 FUN_001c5ba0(void* a, void* b, void* c, void* d) {
    return FUN_001cd704(a, b, c, 0, 0, d);
}
}
