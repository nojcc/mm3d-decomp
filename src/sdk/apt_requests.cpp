/* RVCT 4.1 b1049 matched TU. */
/* Requests to the applet service (docs/sdk.md), with libctru's names. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/applet.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// APT_NotifyToWait (0x13F954): command 0x43.
s32 APT_NotifyToWait(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x430040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// APT_ReplySleepQuery (0x13FB20): command 0x3E. The reply is sent as one byte, copied from its parameter.
s32 APT_ReplySleepQuery(u32 appId, s32 reply) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x3E0080;
    cmd[1] = appId;
    memcpy(&cmd[2], &reply, sizeof(u8));
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// APT_PrepareToJumpToHomeMenu (0x13FC24): command 0x2B.
SdkResult APT_PrepareToJumpToHomeMenu(void) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x2B0000;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_PrepareToStartSystemApplet (0x13FC54): command 0x19.
SdkResult APT_PrepareToStartSystemApplet(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x190040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_ReplySleepNotificationComplete (0x13FC8C): command 0x3F.
s32 APT_ReplySleepNotificationComplete(u32 appId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x3F0040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// APT_IsRegistered (0x1549D4): command 0x9. Its byte is copied out of the answer.
s32 APT_IsRegistered(s32 appId, s8* out) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x90040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result.value;
    }
    memcpy(out, &cmd[2], sizeof(*out));
    return cmd[1];
}

// APT_SleepSystem (0x130270): command 0x42, which takes two words.
SdkResult APT_SleepSystem(u32 unk_0, u32 unk_4) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x420080;
    cmd[1] = unk_0;
    cmd[2] = unk_4;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_InquireNotification (0x1302A8): command 0xB. The notification is one byte of the answer.
SdkResult APT_InquireNotification(u32 appId, u8* notification) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xB0040;
    cmd[1] = appId;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    memcpy(notification, &cmd[2], sizeof(*notification));
    return cmd[1];
}

// APT_Enable (0x1302EC): command 3.
SdkResult APT_Enable(u32 attributes) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x30040;
    cmd[1] = attributes;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_PrepareToCloseApplication (0x108C54): command 0x22. The flag is copied into its word through the argument's
// address (ldrb/strb at 0x108C64).
SdkResult APT_PrepareToCloseApplication(bool cancelPreload) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x220040;
    memcpy(&cmd[1], &cancelPreload, sizeof(cancelPreload));
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_SetScreenCapturePostPermission (0x108C90): command 0x55. The permission is copied into its word through the
// argument's address (ldrb/strb at 0x108CA0).
SdkResult APT_SetScreenCapturePostPermission(u8 permission) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x550040;
    memcpy(&cmd[1], &permission, sizeof(permission));
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_CancelLibraryApplet (0x115420): command 0x3B. The flag is copied into its word through the argument's address
// (ldrb/strb at 0x115430).
SdkResult APT_CancelLibraryApplet(bool all) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x3B0040;
    memcpy(&cmd[1], &all, sizeof(all));
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    return cmd[1];
}

// APT_Initialize (0x115374): command 2. The two handles of the answer are the signal and resume events.
SdkResult APT_Initialize(u32 appId, u32 attributes, u32* signalEvent, u32* resumeEvent) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x20080;
    cmd[1] = appId;
    cmd[2] = attributes;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    *signalEvent = cmd[3];
    *resumeEvent = cmd[4];
    return cmd[1];
}

// APT_GetLockHandle (0x1153C4): command 1. The lock's handle is the answer's last word, after the two others are
// stored.
SdkResult APT_GetLockHandle(u32* lockHandle, u32 flags, u32* unk_8, u32* unk_C) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x10040;
    cmd[1] = flags;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    *unk_8 = cmd[2];
    *unk_C = cmd[3];
    *lockHandle = cmd[5];
    return cmd[1];
}

// APT_CancelParameter (0x13FA38): command 0xF. The two checks are sent as one byte each, copied through their
// arguments' addresses (ldrb/strb at 0x13FA4C and 0x13FA58), and one byte of the answer is copied out (0x13FA78).
SdkResult APT_CancelParameter(u32 checkSender, u32 sender, u32 checkReceiver, u32 receiver, s8* canceled) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xF0100;
    memcpy(&cmd[1], &checkSender, sizeof(u8));
    cmd[2] = sender;
    memcpy(&cmd[3], &checkReceiver, sizeof(u8));
    cmd[4] = receiver;
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    memcpy(canceled, &cmd[2], sizeof(*canceled));
    return cmd[1];
}

// APT_GetAppletManInfo (0x13FB64): command 5. The position is sent as one byte, copied from its parameter, and the
// answer's first value is one byte too (0x13FBA0).
SdkResult APT_GetAppletManInfo(u8 position, u8* outPosition, u32* requestedAppId, u32* homeMenuAppId,
                               u32* currentAppId) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x50040;
    memcpy(&cmd[1], &position, sizeof(position));
    SdkResult result(svcSendSyncRequest(D_006A454C));
    if (result.IsFailure()) {
        return result;
    }
    memcpy(outPosition, &cmd[2], sizeof(*outPosition));
    *requestedAppId = cmd[3];
    *homeMenuAppId = cmd[4];
    *currentAppId = cmd[5];
    return cmd[1];
}
}
