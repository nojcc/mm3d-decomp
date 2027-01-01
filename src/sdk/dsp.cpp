/* RVCT 4.1 b1049 matched TU. */
/* Requests to the DSP service (docs/sdk.md), with libctru's names. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/ipc.h"
#include "sdk/result.h"
#include "unk_6a3ea4.h"

extern "C" {

// DSP_LoadComponent (0x151C24): command 0x11. The two masks are copied from their parameters, the component is sent as
// a buffer the service reads, and one byte of the answer is copied out (0x151C6C).
s32 DSP_LoadComponent(u32* session, const void* component, u32 size, u16 programMask, u16 dataMask, s8* loaded) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x1100C2;
    cmd[1] = size;
    memcpy(&cmd[2], &programMask, sizeof(programMask));
    memcpy(&cmd[3], &dataMask, sizeof(dataMask));
    cmd[4] = IPC_Desc_Buffer(size, IPC_BUFFER_R);
    cmd[5] = (u32)component;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    memcpy(loaded, &cmd[2], sizeof(*loaded));
    return cmd[1];
}

// DSP_UnloadComponent (0x151C84): command 0x12.
s32 DSP_UnloadComponent(u32* handle) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x120000;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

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

// DSP_RegisterInterruptEvents (0x17AC78): command 0x15. The handle follows a descriptor word of 0.
s32 DSP_RegisterInterruptEvents(u32* session, u32 handle, u32 interrupt, u32 channel) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x150082;
    cmd[1] = interrupt;
    cmd[2] = channel;
    cmd[3] = 0;
    cmd[4] = handle;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// DSP_SetSemaphore (0x192C70): command 0x7. The value is copied into the command word from the stack (0x192C80).
s32 DSP_SetSemaphore(u32* session, u16 value) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x70040;
    memcpy(&cmd[1], &value, sizeof(value));
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// DSP_RecvDataIsReady (0x192CA8): command 0x2. The register number is copied into the command word from the stack
// (0x192CBC), and only the answer's byte is read (0x192CD4).
s32 DSP_RecvDataIsReady(u32* session, u16 registerNumber, u8* isReady) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x20040;
    memcpy(&cmd[1], &registerNumber, sizeof(registerNumber));
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    memcpy(isReady, &cmd[2], sizeof(*isReady));
    return cmd[1];
}

// DSP_ConvertProcessAddressFromDspDram (0x192D9C): command 0xC.
s32 DSP_ConvertProcessAddressFromDspDram(u32* session, u32 address, u32* out) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xC0040;
    cmd[1] = address;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    *out = cmd[2];
    return cmd[1];
}

// DSP_RecvData (0x192DD8): command 0x1. The register number is copied into the command word from the stack
// (0x192DEC), and only the answer's halfword is read (0x192E04).
s32 DSP_RecvData(u32* session, u16 registerNumber, u16* data) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x10040;
    memcpy(&cmd[1], &registerNumber, sizeof(registerNumber));
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    memcpy(data, &cmd[2], sizeof(*data));
    return cmd[1];
}

// DSP_FlushDataCache (0x1B4484): command 0x13. The process's handle follows a descriptor word of 0.
s32 DSP_FlushDataCache(u32* session, u32 process, u32 address, u32 size) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x130082;
    cmd[1] = address;
    cmd[2] = size;
    cmd[3] = 0;
    cmd[4] = process;
    SdkResult result(svcSendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
