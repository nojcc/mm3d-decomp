/* armcc 5.04 b82 matched TU. */
/* srvGetServiceHandle (0x16356C): checks a service session before a request. While the session's open count
 * (D_006B08C0[1]) is not positive it returns the result 0xD8A067F8, and for a name over 8 long the result 0xD9006405;
 * otherwise it hands its arguments to srvGetServiceHandleDirect, which sends command 0x0005 0100 to the session's
 * handle (svc 0x32) and stores the reply word through the first argument. Written from the game's code. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"
#include "sdk/srv.h"

extern "C" {

extern s32 D_006B08C0[2]; // the session: its open count is the second word

SdkResult srvGetServiceHandle(u32* out, const char* name, s32 length, s32 flags) {
    if (D_006B08C0[1] <= 0) {
        return 0xD8A067F8;
    }
    if (length > 8) {
        return 0xD9006405;
    }
    return srvGetServiceHandleDirect(out, name, length, flags);
}
}
