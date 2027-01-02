/* RVCT 4.1 b1049 matched TU. */
/* Requests to the GSP service (docs/sdk.md); FUN_0012f7a8 is probably GSPGPU_UnregisterInterruptRelayQueue. No assert
 * string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/gspgpu.h"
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

// GSPGPU_SaveVramSysArea (0x1541A4): command 0x19.
s32 GSPGPU_SaveVramSysArea(u32* handle) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x190000;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// GSPGPU_RestoreVramSysArea (0x1541CC): command 0x1A.
s32 GSPGPU_RestoreVramSysArea(u32* handle) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x1A0000;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// GSPGPU_TriggerCmdReqQueue (0x164F24): command 0xC.
s32 GSPGPU_TriggerCmdReqQueue(u32* handle) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xC0000;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// GSPGPU_SetLcdForceBlack (0x164EEC): command 0xB. Its byte is copied from the parameter.
s32 GSPGPU_SetLcdForceBlack(u32* handle, u8 flags) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xB0040;
    memcpy(&cmd[1], &flags, sizeof(flags));
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// GSPGPU_SetInternalPriorities (0x114FF0): command 0x1E. FUN_00108a10 passes it one of three pairs of priorities.
s32 GSPGPU_SetInternalPriorities(u32* handle, u32 priority, u32 priorityWithDmaRequest) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x1E0080;
    cmd[1] = priority;
    cmd[2] = priorityWithDmaRequest;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// GSPGPU_FlushDataCache (0x13F2E8): command 8. The third word is the descriptor of one shared handle, the process's.
s32 GSPGPU_FlushDataCache(u32* handle, u32 process, const void* address, u32 size) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x80082;
    cmd[1] = (u32)address;
    cmd[2] = size;
    cmd[3] = 0;
    cmd[4] = process;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// GSPGPU_AcquireRight (0x13F27C): command 0x16. The flags byte is copied into its word through the argument's address
// (ldrb/strb at 0x13F290); the zero is the descriptor of one shared handle, the process's.
s32 GSPGPU_AcquireRight(u32* handle, u32 process, s8 flags) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x160042;
    memcpy(&cmd[1], &flags, sizeof(flags));
    cmd[2] = 0;
    cmd[3] = process;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// GSPGPU_RegisterInterruptRelayQueue (0x1541F4): command 0x13. The event handle follows a descriptor word of 0.
s32 GSPGPU_RegisterInterruptRelayQueue(u32* handle, u32 eventHandle, u32 flags, u32* memHandle, u32* threadId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x130042;
    cmd[1] = flags;
    cmd[2] = 0;
    cmd[3] = eventHandle;
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    *threadId = cmd[2];
    *memHandle = cmd[4];
    return cmd[1];
}
}
