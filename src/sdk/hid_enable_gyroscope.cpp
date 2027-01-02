/* RVCT 4.1 b1049 matched TU. */
/* HIDUSER_EnableGyroscope (0x114af0): a request to the input service, command 0x130000 (docs/sdk.md). No assert string
 * names the file, so the name is a placeholder. Written from the game's code. */
#include "sdk/hid.h"
#include "sdk/result.h"
#include "sdk/ipc.h"

extern "C" {

s32 HIDUSER_EnableGyroscope(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x130000;
    SdkResult result(svcSendSyncRequest(D_006B0838));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
