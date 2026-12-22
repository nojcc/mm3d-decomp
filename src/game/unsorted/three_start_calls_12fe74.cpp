/* armcc 5.04 b82 matched TU. */
/* FUN_0012fe74 (0x12FE74): calls FUN_0012f878 with 0, FUN_0012fc2c with 1, then FUN_0012fe90. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_0012f878(u8 value);  // 0x12F878
void FUN_0012fc2c(u32 value); // 0x12FC2C
void FUN_0012fe90(void);      // 0x12FE90

void FUN_0012fe74(void) {
    FUN_0012f878(0);
    FUN_0012fc2c(1);
    FUN_0012fe90();
}
}
