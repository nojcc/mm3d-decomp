/* RVCT 4.1 b1049 matched TU. */
/* FUN_001081d4 (0x1081D4), probably libctru's __sync_init: creates the address arbiter the locks and events wait on,
 * once (docs/sdk.md). No assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/result.h"

extern "C" {
extern u32 D_006B08A4; // the arbiter's handle

SdkResult svcCreateAddressArbiter(u32* out);

void FUN_001081d4(void) {
    if (D_006B08A4 == 0) {
        u32 handle = 0;
        SdkResult result = svcCreateAddressArbiter(&handle);

        if (!result.IsFailure()) {
            D_006B08A4 = handle;
        }
    }
}
}
