/* RVCT 4.1 b1049 matched TU. */
/* Requests to the applet service (docs/sdk.md), with libctru's names. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/applet.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// APT_NotifyToWait (0x13F954): command 0x43.
s32 APT_NotifyToWait(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x430040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// APT_PrepareToStartSystemApplet (0x13FC54): command 0x19.
SdkResult APT_PrepareToStartSystemApplet(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x190040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_ReplySleepNotificationComplete (0x13FC8C): command 0x3F.
s32 APT_ReplySleepNotificationComplete(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x3F0040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
