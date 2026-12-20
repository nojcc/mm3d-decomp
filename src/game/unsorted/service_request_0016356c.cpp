/* armcc 5.04 b82 matched TU. */
/* FUN_0016356c (0x16356C): checks a service session before a request. While the session's open count
 * (D_006B08C0[1]) is not positive it returns the result 0xD8A067F8, and for a count over 8 the result 0xD9006405;
 * otherwise it hands its arguments to FUN_0012ec2c, which sends command 0x0005 0100 to the session's handle
 * (svc 0x32) and stores the reply word through the first argument. Written from the game's code. No assert string
 * names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

extern s32 D_006B08C0[2]; // the session: its open count is the second word

s32 FUN_0012ec2c(u32* out, s32 arg1, s32 count, s32 arg3); // 0x12EC2C, the request

s32 FUN_0016356c(u32* out, s32 arg1, s32 count, s32 arg3) {
    if (D_006B08C0[1] <= 0) {
        return 0xD8A067F8;
    }
    if (count > 8) {
        return 0xD9006405;
    }
    return FUN_0012ec2c(out, arg1, count, arg3);
}
}
