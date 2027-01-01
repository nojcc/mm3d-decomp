/* RVCT 4.1 b1049 matched TU. */
/* FSUSER_InitializeWithSdkVersion_WithSession (0x113174): keeps the session and sends it the SDK's version.
 * FSUSER_CloseArchive (0x12D908): the request that closes an archive. Written from the game's code. */
#include "sdk/fs.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

s32 FSUSER_InitializeWithSdkVersion_WithSession(u32 session) {
    D_006A3EE8.session = session;
    u32 handle = session;
    FSUSER_InitializeWithSdkVersion(&handle, 0x070101C8);
    return 0;
}

s32 FSUSER_CloseArchive(u32* handle, u64 archive) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x80E0080;
    cmd[1] = (u32)archive;
    cmd[2] = (u32)(archive >> 32);
    SdkResult result(svcSendSyncRequest(*handle));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
