/* RVCT 4.1 b1049 matched TU. */
/* Requests to the network daemon manager, ndm:u (docs/sdk.md), with libctru's names. No assert string names the file,
 * so the name is a placeholder. Written from the game's code. */
#include "sdk/ipc.h"
#include "sdk/ndm.h"

extern "C" {

// NDMU_SuspendDaemons (0x122B50): command 6.
SdkResult NDMU_SuspendDaemons(u32 daemonMask) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x60040;
    cmd[1] = daemonMask;
    SdkResult result(svcSendSyncRequest(D_006B09B4));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}
}
