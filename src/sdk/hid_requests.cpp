/* RVCT 4.1 b1049 matched TU. */
/* Requests to the input service (docs/sdk.md), with libctru's names. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "sdk/hid.h"
#include "sdk/ipc.h"
#include "sdk/result.h"

extern "C" {

// HIDUSER_GetHandles (0x114A78): command 0xA. The answer's handles are the shared memory's and five events'.
s32 HIDUSER_GetHandles(u32* sharedMemory, u32* pad0Event, u32* pad1Event, u32* accelerometerEvent, u32* gyroscopeEvent,
                       u32* debugPadEvent) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0xA0000;
    SdkResult result(svcSendSyncRequest(D_006B0838));
    if (result.IsFailure()) {
        return result.value;
    }
    *sharedMemory = cmd[3];
    *pad0Event = cmd[4];
    *pad1Event = cmd[5];
    *accelerometerEvent = cmd[6];
    *gyroscopeEvent = cmd[7];
    *debugPadEvent = cmd[8];
    return cmd[1];
}
}
