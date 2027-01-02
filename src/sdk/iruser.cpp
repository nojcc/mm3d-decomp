/* RVCT 4.1 b1049 matched TU. */
/* Requests to the ir:USER service (docs/sdk.md), whose command names are Azahar's. No assert string names the file,
 * so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/infrared.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// FUN_001d5d98 (0x1D5D98): command 0xB. The event's handle is word 3 of the answer.
s32 FUN_001d5d98(u32* event) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xB0000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    *event = cmd[3];
    return cmd[1];
}

// FUN_001d5dd4 (0x1D5DD4): command 0x19.
SdkResult FUN_001d5dd4(s32 count) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x190040;
    cmd[1] = count;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// FUN_001d95d0 (0x1D95D0): command 0xA. The event's handle is word 3 of the answer.
s32 FUN_001d95d0(u32* event) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xA0000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    *event = cmd[3];
    return cmd[1];
}

// FUN_001d960c (0x1D960C): command 0x6. Its byte is copied from its parameter (0x1D961C).
s32 FUN_001d960c(u8 value) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x60040;
    memcpy(&cmd[1], &value, sizeof(value));
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// FUN_001d9648 (0x1D9648): command 0xC. The event's handle is word 3 of the answer.
s32 FUN_001d9648(u32* event) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xC0000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result.value;
    }
    *event = cmd[3];
    return cmd[1];
}
}
