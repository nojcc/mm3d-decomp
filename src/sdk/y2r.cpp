/* RVCT 4.1 b1049 matched TU. */
/* Requests to y2r:u, and a wrapper that starts a conversion through it (docs/sdk.md). No assert string names the file,
 * so the name is a placeholder. Written from the game's code. */
#include "sdk/ipc.h"
#include "global.h"
#include "sdk/error.h"

extern "C" {

SdkResult Y2RU_StartConversion(void); // 0x17B568

// Y2RU_DriverFinalize (0x12EC88): command 0x2C.
s32 Y2RU_DriverFinalize(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x2C0000;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_DriverInitialize (0x12ECB8): command 0x2B.
s32 Y2RU_DriverInitialize(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x2B0000;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

SdkResult Y2RU_StartConversion_CheckResult(void) {
    SdkResult result(Y2RU_StartConversion());

    if (result.value == (s32)0xC9405001) {
        return result;
    }
    Sdk_PanicIfFailed(result);
    return 0;
}

// Y2RU_StopConversion (0x17B4FC): command 0x27.
s32 Y2RU_StopConversion(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x270000;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetRotation (0x17B2D8): command 0x5. The value is copied into the command word from the stack
// (0x17B2E8).
s32 Y2RU_SetRotation(u8 rotation) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x50040;
    memcpy(&cmd[1], &rotation, sizeof(rotation));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetInputLines (0x17B484): command 0x1C. The value is copied into the command word from the stack
// (0x17B494).
s32 Y2RU_SetInputLines(u16 lines) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x1C0040;
    memcpy(&cmd[1], &lines, sizeof(lines));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetInputFormat (0x17B4C0): command 0x1. The value is copied into the command word from the stack
// (0x17B4D0).
s32 Y2RU_SetInputFormat(u8 format) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x10040;
    memcpy(&cmd[1], &format, sizeof(format));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetOutputFormat (0x17B52C): command 0x3. The value is copied into the command word from the stack
// (0x17B53C).
s32 Y2RU_SetOutputFormat(u8 format) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x30040;
    memcpy(&cmd[1], &format, sizeof(format));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_IsBusyConversion (0x17B598): command 0x28. Only the answer's byte is read (0x17B5C0).
s32 Y2RU_IsBusyConversion(s8* out) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x280000;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    memcpy(out, &cmd[2], sizeof(*out));
    return cmd[1];
}

// Y2RU_SetBlockAlignment (0x17B5D4): command 0x7. The value is copied into the command word from the stack
// (0x17B5E4).
s32 Y2RU_SetBlockAlignment(u8 alignment) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x70040;
    memcpy(&cmd[1], &alignment, sizeof(alignment));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetInputLineWidth (0x17B610): command 0x1A. The value is copied into the command word from the stack
// (0x17B620).
s32 Y2RU_SetInputLineWidth(u16 width) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x1A0040;
    memcpy(&cmd[1], &width, sizeof(width));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_GetTransferEndEvent (0x17B64C): command 0xF.
s32 Y2RU_GetTransferEndEvent(u32* out) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xF0000;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    *out = cmd[3];
    return cmd[1];
}

// Y2RU_SetStandardCoefficient (0x17B688): command 0x20. The value is copied into the command word from the stack
// (0x17B698).
s32 Y2RU_SetStandardCoefficient(u8 coefficient) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x200040;
    memcpy(&cmd[1], &coefficient, sizeof(coefficient));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetTransferEndInterrupt (0x17B6C4): command 0xD. The value is copied into the command word from the stack
// (0x17B6D8).
s32 Y2RU_SetTransferEndInterrupt(bool enable) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xD0040;
    memcpy(&cmd[1], &enable, sizeof(enable));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetAlpha (0x17B700): command 0x22. The value is copied into the command word from the stack
// (0x17B710).
s32 Y2RU_SetAlpha(u16 alpha) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x220040;
    memcpy(&cmd[1], &alpha, sizeof(alpha));
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetSendingU (0x17B314): command 0x11. The halfwords are copied from their parameters, and the process handle
// follows a descriptor word of 0.
s32 Y2RU_SetSendingU(u32 handle, s32 buffer, s32 size, s32 transferUnit, s32 transferGap) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x110102;
    cmd[1] = buffer;
    cmd[2] = size;
    memcpy(&cmd[3], &transferUnit, sizeof(s16));
    memcpy(&cmd[4], &transferGap, sizeof(s16));
    cmd[5] = 0;
    cmd[6] = handle;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetSendingV (0x17B370): command 0x12. The halfwords are copied from their parameters, and the process handle
// follows a descriptor word of 0.
s32 Y2RU_SetSendingV(u32 handle, s32 buffer, s32 size, s32 transferUnit, s32 transferGap) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x120102;
    cmd[1] = buffer;
    cmd[2] = size;
    memcpy(&cmd[3], &transferUnit, sizeof(s16));
    memcpy(&cmd[4], &transferGap, sizeof(s16));
    cmd[5] = 0;
    cmd[6] = handle;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetSendingY (0x17B3CC): command 0x10. The halfwords are copied from their parameters, and the process handle
// follows a descriptor word of 0.
s32 Y2RU_SetSendingY(u32 handle, s32 buffer, s32 size, s32 transferUnit, s32 transferGap) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x100102;
    cmd[1] = buffer;
    cmd[2] = size;
    memcpy(&cmd[3], &transferUnit, sizeof(s16));
    memcpy(&cmd[4], &transferGap, sizeof(s16));
    cmd[5] = 0;
    cmd[6] = handle;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// Y2RU_SetReceiving (0x17B428): command 0x18. The halfwords are copied from their parameters, and the process handle
// follows a descriptor word of 0.
s32 Y2RU_SetReceiving(u32 handle, s32 buffer, s32 size, s32 transferUnit, s32 transferGap) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x180102;
    cmd[1] = buffer;
    cmd[2] = size;
    memcpy(&cmd[3], &transferUnit, sizeof(s16));
    memcpy(&cmd[4], &transferGap, sizeof(s16));
    cmd[5] = 0;
    cmd[6] = handle;
    SdkResult result(svcSendSyncRequest(D_006A4080));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
