/* RVCT 4.1 b1049 matched TU. */
/* FUN_0013c7c0 (0x13C7C0): closes a session of a configuration service (docs/sdk.md). No assert string names the file,
 * so the name is a placeholder. Written from the game's code. */
#include "sdk/cfg.h"
#include "sdk/error.h"

__svc(0x23) s32 svcCloseHandle(u32 handle);

extern "C" {

SdkResult FUN_0013c7c0(u32* session) {
    s32 result;

    if (*session == 0) {
        result = 0xD8A103F7;
    } else {
        result = svcCloseHandle(*session);
        Sdk_PanicIfFailed(result);
        *session = D_00630AA8.closedHandle;
    }
    return result;
}
}
