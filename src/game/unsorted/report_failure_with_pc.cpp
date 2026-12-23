/* armcc 5.04 b82 matched TU. */
/* Calls a function and reports a failure with the pc, taken before the test. No assert string names the file. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/result.h"

static inline void FatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_0013caf0(result.value, pc);
    }
}

extern "C" {

void FUN_0013024c(void) {
    FUN_0013f6f4();
    FatalIfFailed(FUN_0013fc8c(FUN_0013f458()), __current_pc());
    FUN_0013f74c();
}

void FUN_0013f728(void) {
    FUN_0013f6f4();
    FatalIfFailed(FUN_0013f954(FUN_0013f458()), __current_pc());
    FUN_0013f74c();
}

void FUN_0013f85c(void* arg0) {
    FUN_0013f6f4();
    FatalIfFailed(FUN_0013fb20(FUN_0013f458(), arg0), __current_pc());
    FUN_0013f74c();
}

s8 FUN_005d03e4(s32 arg0) {
    s8 out;

    FUN_0013f6f4();
    FatalIfFailed(FUN_001549d4(arg0, &out), __current_pc());
    FUN_0013f74c();
    return out;
}
}
