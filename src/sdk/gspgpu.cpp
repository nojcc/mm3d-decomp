/* RVCT 4.1 b1049 matched TU. */
/* A request to the GSP service, probably GSPGPU_UnregisterInterruptRelayQueue (docs/sdk.md). No assert string names the
 * file, so the name is a placeholder. Written from the game's code. */
#include "sdk/result.h"
#include "types.h"

__svc(0x32) s32 Gspgpu_SendSyncRequest(u32 session);

static inline u32* GetCommandBuffer(void) {
    register u32 tls __asm("cp15:0:c13:c0:3");

    return (u32*)(tls + 0x80);
}

extern "C" {

s32 FUN_0012f7a8(u32* session) {
    u32* cmd = GetCommandBuffer();

    cmd[0] = 0x140000;
    SdkResult result(Gspgpu_SendSyncRequest(*session));
    if (result.IsFailure()) {
        return result.value;
    }
    return cmd[1];
}
}
