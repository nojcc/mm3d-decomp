/* RVCT 4.1 b1049 matched TU. */
/* FSUSER_InitializeWithSdkVersion_WithSession (0x113174): keeps the session and sends it the SDK's version. Written
 * from the game's code. */
#include "sdk/fs.h"

extern "C" {

s32 FSUSER_InitializeWithSdkVersion_WithSession(u32 session) {
    D_006A3EE8.session = session;
    u32 handle = session;
    FSUSER_InitializeWithSdkVersion(&handle, 0x070101C8);
    return 0;
}
}
