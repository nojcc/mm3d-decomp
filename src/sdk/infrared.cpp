/* RVCT 4.1 b1049 matched TU. */
/* Sends through the infrared service, releases what has been read and makes requests to ir:USER (docs/sdk.md). No
 * assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "sdk/ipc.h"
#include "sdk/infrared.h"
#include "unk_6b0970.h"

// Reports a failure, except one of level -7 or 0xF9610C02.
inline void Infrared_ThrowIfFailed(SdkResult result) {
    if (SdkResult_Failed(result) && result.GetLevel() != -7 && result.value != (s32)0xF9610C02) {
        FUN_00192e1c(result.value, __current_pc());
    }
}

static inline InfraredResult CheckNotLost(void) {
    if (D_006B0970.unk_C->unk_8 == 4) {
        return 0xF9610C02;
    }
    return 0;
}

static inline InfraredResult CheckReady(void) {
    if (D_006B0970.unk_C->unk_E == 0) {
        return 0xC8A10C01;
    }
    return 0;
}

static inline InfraredResult CheckNotConnecting(void) {
    if (D_006B0970.unk_C->unk_8 == 1) {
        return 0xC8A10C0D;
    }
    return 0;
}

static inline InfraredResult CheckConnected(void) {
    if (D_006B0970.unk_C->unk_8 != 2) {
        return 0xC8A10C0D;
    }
    return 0;
}

#define RETURN_IF_FAILED(expression)         \
    {                                        \
        InfraredResult failure = expression; \
        if (SdkResult_Failed(failure)) {     \
            return failure;                  \
        }                                    \
    }

extern "C" {

// IRUSER_Disconnect (0x151700): command 9.
SdkResult IRUSER_Disconnect(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x90000;
    SdkResult result(svcSendSyncRequest(D_006B09B0));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// IRUSER_FinalizeIrNop (0x151730): command 2.
s32 IRUSER_FinalizeIrNop(void) {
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

SdkResult FUN_001d016c(void) {
    RETURN_IF_FAILED(CheckNotLost());
    RETURN_IF_FAILED(CheckReady());
    RETURN_IF_FAILED(CheckNotConnecting());
    InfraredResult result(0);
    if (D_006B0970.readCount > 0) {
        result = IRUSER_ReleaseReceivedData(D_006B0970.readCount);
        if (!result.IsFailure()) {
            D_006B0970.readCount = 0;
        } else {
            Infrared_ThrowIfFailed(result);
        }
    } else {
        RETURN_IF_FAILED(CheckConnected());
    }
    return result;
}

SdkResult FUN_001d5d44(const void* buffer, s32 size) {
    SdkResult result(0);

    if ((u32)size <= 252) {
        result = IRUSER_SendIrNop(buffer, size);
    } else {
        result = FUN_001d9588(buffer, size);
    }
    Infrared_ThrowIfFailed(result);
    return result;
}
}
