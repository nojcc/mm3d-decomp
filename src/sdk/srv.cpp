/* RVCT 4.1 b1049 matched TU. */
/* Requests to the service manager, srv: (docs/sdk.md), with libctru's names. No assert string names the file, so the
 * name is a placeholder. Written from the game's code. */
#include "sdk/ipc.h"
#include "sdk/srv.h"

extern "C" {

// FUN_00114d10 (0x114D10): command 2. The answer carries the notification semaphore's handle.
SdkResult FUN_00114d10(u32* semaphore) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x20000;
    SdkResult result(svcSendSyncRequest(D_006B08C8));
    if (result.IsFailure()) {
        return result;
    }
    *semaphore = cmd[3];
    return cmd[1];
}

// FUN_00122bc4 (0x122BC4): command 0xB.
SdkResult FUN_00122bc4(u32* notificationId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xB0000;
    SdkResult result(svcSendSyncRequest(D_006B08C8));
    if (result.IsFailure()) {
        return result;
    }
    *notificationId = cmd[2];
    return cmd[1];
}

// FUN_00193954 (0x193954): command 0xC.
SdkResult FUN_00193954(u32 notificationId, u32 flags) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xC0080;
    cmd[1] = notificationId;
    cmd[2] = flags;
    SdkResult result(svcSendSyncRequest(D_006B08C8));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
