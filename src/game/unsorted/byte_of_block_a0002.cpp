/* armcc 5.04 b82 matched TU. */
/* CFGU_GetSystemLanguage (0x13C784): the byte CFGU_GetConfigInfoBlk2 gives for the block 0xA0002, reporting a failure
 * with the pc. Written from the game's code. */
#include "global.h"
#include "grezzo/result.h"
#include "grezzo/class_0063acdc.h"

static inline void FatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_00192e1c(result.value, pc);
    }
}

extern "C" {

u8 CFGU_GetSystemLanguage(void) {
    u8 out = D_00630AB0;

    FatalIfFailed(CFGU_GetConfigInfoBlk2(&out, 1, 0xA0002), __current_pc());
    return out;
}
}
