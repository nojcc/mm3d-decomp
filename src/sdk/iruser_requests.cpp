/* RVCT 4.1 b1049 matched TU. */
/* Requests to the ir:USER service that only send a command (docs/sdk.md). No assert string names the file, so the
 * name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/infrared.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// FUN_00151700 (0x151700): command 9.
SdkResult FUN_00151700(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x90000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// FUN_00151730 (0x151730): command 2.
s32 FUN_00151730(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x20000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// FUN_00151760 (0x151760): command 4, probably IRUSER_ClearSendBuffer.
s32 FUN_00151760(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x40000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// FUN_00151790 (0x151790): command 3, probably IRUSER_ClearReceiveBuffer.
s32 FUN_00151790(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x30000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
