/* armcc 5.04 b82 matched TU. */
/* FUN_001486cc (0x1486CC): adds its argument to the word at D_006A3A88, a running total (callers 0x1327F0,
 * FUN_00140e10 and 0x5E6600). Written from the game's code: no zeldaret counterpart. No assert string names the file,
 * so the name is a placeholder. */
#include "global.h"

extern "C" {

extern u32 D_006A3A88;

void FUN_001486cc(u32 amount) {
    D_006A3A88 += amount;
}
}
