/* RVCT 4.1 b1049 matched TU. */
/* Requests to the DSP service (docs/sdk.md), with libctru's names. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/ipc.h"
#include "sdk/result.h"
#include "unk_6a3ea4.h"

extern "C" {

// DSP_ForceHeadphoneOut (0x151CAC): command 0x20. Its byte is copied from the parameter.
s32 DSP_ForceHeadphoneOut(u32* session, s8 force) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x200040;
    memcpy(&cmd[1], &force, sizeof(force));
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// DSP_SetSemaphoreMask (0x17AC0C): command 0x17. The mask is copied from the parameter.
s32 DSP_SetSemaphoreMask(u32* session, u16 mask) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x170040;
    memcpy(&cmd[1], &mask, sizeof(mask));
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// DSP_GetSemaphoreHandle (0x17AC44): command 0x16.
s32 DSP_GetSemaphoreHandle(u32* session, u32* semaphore) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x160000;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    *semaphore = cmd[3];
    return cmd[1];
}
}
