/* armcc 5.04 b82 matched TU. */
/* FUN_0011108c (0x11108C): frees a block of the memory the caller names: the device memory or one of D_007B1558's
 * heaps. Written from the game's code. */
#include "global.h"
#include "unk_7b1558.h"

extern "C" {

#ifdef NON_MATCHING
// The code is the game's, but config/us/functions.csv keeps FUN_0011f3a0, which it calls, inside another function's
// row.
void FUN_0011108c(s32 area, u32 aim, u32 id, void* ptr) {
    Unk7B1558* heaps = &D_007B1558;

    switch (area) {
        case 0x10000:
            FUN_001ccdb4()->Free(ptr);
            break;
        case 0x20000:
            FUN_0011f3a0(&heaps->unk_04, ptr);
            break;
        case 0x30000:
            FUN_0011f3a0(&heaps->unk_30, ptr);
            break;
    }
}
#endif
}
