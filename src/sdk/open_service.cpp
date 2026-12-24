/* RVCT 4.1 b1049 matched TU. */
/* FUN_0013c804 (0x13C804): starts the service manager and opens a session to the named service, unless there is one.
 * The openers of cfg:i and cfg:s (src/sdk/cfg.cpp) call it. No assert string names the file. Written from the game's
 * code. */
#include "sdk/error.h"
#include "sdk/srv.h"

extern "C" {

SdkResult FUN_0013c804(u32* session, const char* name) {
    Sdk_PanicIfFailed(srvInit());
    if (*session != 0) {
        return 0xD8A103F9;
    }
    SdkResult result(srvGetServiceHandle(session, name, strlen(name), 0));
    if (result.IsFailure()) {
        return 0xD92103FB;
    }
    return result;
}
}
