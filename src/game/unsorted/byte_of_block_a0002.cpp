/* armcc 5.04 b82 matched TU. */
/* FUN_0013c784 (0x13C784): the byte FUN_0012dc84 gives for the block 0xA0002, reporting a failure with the pc. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/result.h"
#include "grezzo/class_0063acdc.h"

static inline void FatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_00192e1c(result.value, pc);
    }
}

extern "C" {

u8 FUN_0013c784(void) {
    u8 out = D_00630AB0;

    FatalIfFailed(FUN_0012dc84(&out, 1, 0xA0002), __current_pc());
    return out;
}
}
