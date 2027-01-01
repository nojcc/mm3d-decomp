/* RVCT 4.1 b1049 matched TU. */
/* Requests to the configuration service (docs/sdk.md), with libctru's names. No assert string names the file, so the
 * name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/cfg.h"
#include "sdk/ipc.h"

extern "C" {

// CFGU_SecureInfoGetRegion (0x1622B0): command 0x2. Its byte is copied out of the answer.
SdkResult CFGU_SecureInfoGetRegion(u8* region) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x20000;
    SdkResult result(svcSendSyncRequest(D_006A455C));
    if (result.IsFailure()) {
        return result;
    }
    memcpy(region, &cmd[2], sizeof(*region));
    return cmd[1];
}
}
