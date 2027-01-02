/* RVCT 4.1 b1049 matched TU. */
/* Requests to the camera service (docs/sdk.md). No assert string names the file, so the name is a placeholder. Written
 * from the game's code. */
#include "global.h"
#include "sdk/camera.h"
#include "sdk/ipc.h"

extern "C" {

// FUN_00154de4 (0x154DE4): command 0x3C. Its byte is copied out of the answer.
SdkResult FUN_00154de4(u8* cameras) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x3C0000;
    SdkResult result(svcSendSyncRequest(D_006B094C));
    if (result.IsFailure()) {
        return result;
    }
    memcpy(cameras, &cmd[2], sizeof(*cameras));
    return cmd[1];
}

// FUN_00154e20 (0x154E20): command 0x3D. Its byte is copied from the parameter.
SdkResult FUN_00154e20(u8 cameras) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x3D0040;
    memcpy(&cmd[1], &cameras, sizeof(cameras));
    SdkResult result(svcSendSyncRequest(D_006B094C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// FUN_00154e5c (0x154E5C): command 0x3B. Its byte is copied out of the answer.
SdkResult FUN_00154e5c(u8* cameras) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x3B0000;
    SdkResult result(svcSendSyncRequest(D_006B094C));
    if (result.IsFailure()) {
        return result;
    }
    memcpy(cameras, &cmd[2], sizeof(*cameras));
    return cmd[1];
}

// FUN_00154e98 (0x154E98): command 0x13. Its byte is copied from the parameter.
SdkResult FUN_00154e98(u8 cameras) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x130040;
    memcpy(&cmd[1], &cameras, sizeof(cameras));
    SdkResult result(svcSendSyncRequest(D_006B094C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}
}
