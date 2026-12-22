/* armcc 5.04 b82 matched TU. */
/* FUN_00503534 (0x503534): copies its second argument, as many bytes as its first, to the address FUN_00146190 and
 * FUN_001807d8 give for D_00687DDC. Written from the game's code. */
#include "global.h"

extern "C" {

extern void* D_00687DDC;
u32 FUN_001807d8(void* p);   // 0x1807D8
void* FUN_00146190(void* p); // 0x146190

void FUN_00503534(u32 size, void* src) {
    u32 offset = FUN_001807d8(D_00687DDC);

    memcpy((u8*)FUN_00146190(D_00687DDC) + offset, src, size);
}
}
