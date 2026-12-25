/* RVCT 4.1 b1049 matched TU. */
/* FUN_0011508c (0x11508C), FUN_0012f7f0 (0x12F7F0) and FUN_00154270 (0x154270): the three-bit number in the applet
 * library's state: whether it is 6, the number, and whether it is 2. APT_SendCaptureBufferInfo_Locked (0x1547A8): sends
 * the request with the applet lock held. Written from the game's code. */
#include "sdk/applet.h"

extern "C" {

bool FUN_0011508c(void) {
    return (D_006A3DF8.unk_18 & 7) == 6;
}

u32 FUN_0012f7f0(void) {
    return D_006A3DF8.unk_18 & 7;
}

bool FUN_00154270(void) {
    return (D_006A3DF8.unk_18 & 7) == 2;
}

s32 APT_SendCaptureBufferInfo_Locked(const void* info, u32 size) {
    s32 result;

    FUN_0013f6f4();
    result = APT_SendCaptureBufferInfo(info, size);
    FUN_0013f74c();
    return result;
}
}
