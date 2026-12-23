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

void APT_ReplySleepNotificationComplete_Locked(void) {
    FUN_0013f6f4();
    FatalIfFailed(APT_ReplySleepNotificationComplete(FUN_0013f458()), __current_pc());
    FUN_0013f74c();
}

void APT_NotifyToWait_Locked(void) {
    FUN_0013f6f4();
    FatalIfFailed(APT_NotifyToWait(FUN_0013f458()), __current_pc());
    FUN_0013f74c();
}

void APT_ReplySleepQuery_Locked(void* arg0) {
    FUN_0013f6f4();
    FatalIfFailed(APT_ReplySleepQuery(FUN_0013f458(), arg0), __current_pc());
    FUN_0013f74c();
}

s8 APT_IsRegistered_Locked(s32 arg0) {
    s8 out;

    FUN_0013f6f4();
    FatalIfFailed(APT_IsRegistered(arg0, &out), __current_pc());
    FUN_0013f74c();
    return out;
}
}
