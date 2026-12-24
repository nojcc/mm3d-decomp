/* RVCT 4.1 b1049 matched TU. */
/* APT_CancelParameter_Locked (0x12FB24): cancels the applet's parameter with the applet lock held. No assert
 * string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/applet.h"

extern "C" {

s32 APT_CancelParameter_Locked(u32 checkSender, u32 sender, u32 checkReceiver, u32 receiver) {
    s8 canceled;

    FUN_0013f6f4();
    SdkResult result = APT_CancelParameter(checkSender, sender, checkReceiver, receiver, &canceled);
    u32 pc = __current_pc();
    if (SdkResult_Failed(result)) {
        FUN_0013caf0(result.value, pc);
    }
    FUN_0013f74c();
    return canceled;
}
}
