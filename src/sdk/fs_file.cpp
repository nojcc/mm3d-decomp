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

// FSFILE_OpenLinkFile (0x5C6CFC): command 0x080C. The new handle is word 3 of the answer.
s32 Unk63AE28Client::OpenLinkFile(u32* linkHandle) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x80C0000;
    SdkResult result(svcSendSyncRequest(handle));
    if (result.IsFailure()) {
        return result.value;
    }
    *linkHandle = cmd[3];
    return cmd[1];
}

// FSFILE_Close (0x5C6D8C): command 0x0808.
s32 Unk63AE28Client::Close() {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x8080000;
    SdkResult result(svcSendSyncRequest(handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}

// FSFILE_GetSize (0x5C6E18): command 0x0804. The size is words 2 and 3 of the answer.
s32 Unk63AE28Client::GetSize(s64* size) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x8040000;
    SdkResult result(svcSendSyncRequest(handle));
    if (result.IsFailure()) {
        return result.value;
    }
    *size = *(s64*)&cmd[2];
    return cmd[1];
}

// FSFILE_SetSize (0x5C6E50): command 0x0805. The size is sent low word first.
s32 Unk63AE28Client::SetSize(s64 size) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x8050080;
    cmd[1] = (u32)size;
    cmd[2] = (u32)(size >> 32);
    SdkResult result(svcSendSyncRequest(handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
