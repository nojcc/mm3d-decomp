/* armcc 5.04 b82 matched TU. */
/* Closes a handle (svc 0x23) and tests the result for a failure. No assert string names the file. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/result.h"

__svc(0x23) s32 Unk13D418_CloseHandle(u32 handle);

extern "C" {

void FUN_0013d418(u32* handle) {
    if (D_006A407D) {
        FUN_0012ec88();
        if (Result(Unk13D418_CloseHandle(*handle)).IsFailure()) {
            FUN_001622ec();
        }
        D_006A407D = false;
    }
}

s32 FUN_00162874(void) {
    if (D_006B08A8 != 0) {
        Result result(Unk13D418_CloseHandle(D_006B08A8));

        if (result.IsFailure()) {
            return result.value;
        }
        D_006B08A8 = D_006306D8;
    }
    return 0;
}
}
