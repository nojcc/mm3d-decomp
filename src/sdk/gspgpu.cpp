/* RVCT 4.1 b1049 matched TU. */
/* Requests to the GSP service (docs/sdk.md): GSPGPU_ReleaseRight (0x13F2C0) and, probably,
 * GSPGPU_UnregisterInterruptRelayQueue (0x12F7A8). No assert string names the file, so the name is a placeholder.
 * Written from the game's code. */
#include "sdk/ipc.h"
#include "sdk/result.h"
#include "types.h"

extern "C" {

s32 FUN_0012f7a8(u32* session) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x140000;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

s32 GSPGPU_ReleaseRight(u32* handle) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x170000;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
