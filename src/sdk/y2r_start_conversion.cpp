/* RVCT 4.1 b1049 matched TU. */
/* Y2RU_StartConversion (0x0017b568): sends y2r:u's command 0x260000 (docs/sdk.md). No assert string names the file, so
 * the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

SdkResult Y2RU_StartConversion(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x260000;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}
}
