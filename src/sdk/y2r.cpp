/* RVCT 4.1 b1049 matched TU. */
/* Starts a conversion through y2r:u (docs/sdk.md). No assert string names the file, so the name is a placeholder.
 * Written from the game's code. */
#include "global.h"
#include "sdk/error.h"

extern "C" {

SdkResult Y2RU_StartConversion(void); // 0x17B568

SdkResult Y2RU_StartConversion_CheckResult(void) {
    SdkResult result(Y2RU_StartConversion());

    if (result.value == (s32)0xC9405001) {
        return result;
    }
    Sdk_PanicIfFailed(result);
    return 0;
}
}
