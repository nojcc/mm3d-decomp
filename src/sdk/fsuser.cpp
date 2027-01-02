/* RVCT 4.1 b1049 matched TU. */
/* Requests to the file system service (docs/sdk.md), with libctru's names. No assert string names the file, so the name
 * is a placeholder. Written from the game's code. */
#include "sdk/fs.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// FSUSER_SetPriority (0x1131A0): command 0x862, with the priority.
s32 FSUSER_SetPriority(u32* session, u32 priority) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x8620040;
    cmd[1] = priority;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// FSUSER_GetPriority (0x1515F4): command 0x863.
s32 FSUSER_GetPriority(u32* session, u32* priority) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x8630000;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    *priority = cmd[2];
    return cmd[1];
}
}
