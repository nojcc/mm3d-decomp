/* RVCT 4.1 b1049 matched TU. */
/* Requests to the applet service about library applets (docs/sdk.md), with libctru's names. No assert string names the
 * file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/applet.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// FUN_005d0c60 (0x5D0C60): command 0x16.
SdkResult FUN_005d0c60(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x160040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// FUN_005d0c98 (0x5D0C98): command 0x18.
SdkResult FUN_005d0c98(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x180040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
