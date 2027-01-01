/* RVCT 4.1 b1049 matched TU. */
/* Requests to the PTM service (docs/sdk.md), with libctru's names. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// PTMU_GetStepHistory (0x17AD80): command 0xB. The service writes one halfword for each hour into steps.
s32 PTMU_GetStepHistory(u16* steps, u32 hours, s64 start) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xB00C2;
    cmd[1] = hours;
    cmd[2] = (u32)start;
    cmd[3] = (u32)(start >> 32);
    cmd[4] = IPC_Desc_Buffer(hours * sizeof(*steps), IPC_BUFFER_W);
    cmd[5] = (u32)steps;
    SdkResult result(svcSendSyncRequest(D_006B08A8));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
