/* armcc 5.04 b82 matched TU. */
/* FUN_0016b9b8 (0x16B9B8): writes a block of the data cache back to memory. Written from the game's code; no assert
 * string names the file. */
#include "global.h"

extern "C" {

void FUN_0016b9b8(void* p, u32 size) {
    GSPGPU_FlushDataCache_WithSession(p, size);
}
}
