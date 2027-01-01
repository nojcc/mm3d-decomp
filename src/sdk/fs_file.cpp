/* RVCT 4.1 b1049 matched TU. */
/* Requests on an open file's handle (docs/sdk.md), with libctru's names. No assert string names the file, so the
 * name is a placeholder. Written from the game's code. */
#include "grezzo/class_0063ae28.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

// FSFILE_SetPriority (0x5C6CCC): command 0x080A.
s32 Unk63AE28Client::SetPriority(u32 priority) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x80A0040;
    cmd[1] = priority;
    SdkResult result(svcSendSyncRequest(handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
