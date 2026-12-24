/* RVCT 4.1 b1049 matched TU. */
/* Requests to the applet service that are sent again while it is busy (docs/sdk.md). No assert string names the file,
 * so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/applet.h"
#include "sdk/error.h"

static inline SdkResult PrepareToClose(bool cancel) {
    SdkResult result(0);

    APPLET_REQUEST(result, APT_PrepareToCloseApplication(!cancel));
    return result;
}

extern "C" {

SdkResult FUN_001246d8(bool cancel) {
    FUN_001300d8(false, NULL);
    FUN_0012f858(9);
    SdkResult result(PrepareToClose(cancel));
    Sdk_ThrowIfFailed(result, __current_pc());
    return result;
}

SdkResult FUN_0012fefc(void) {
    FUN_0012f858(14);
    SdkResult result(0);
    APPLET_REQUEST(result, APT_PrepareToJumpToHomeMenu());
    return result;
}

SdkResult FUN_0012ffa8(u32 appId) {
    FUN_001300d8(false, NULL);
    FUN_0012f858(5);
    s32 previous = FUN_0013f418();
    if (previous) {
        FUN_0013f3c4(1);
    }
    SdkResult result(0);
    APPLET_REQUEST(result, APT_PrepareToStartSystemApplet(appId));
    Applet_Restore(previous);
    if (FUN_0013f3fc() && result.value == (s32)0xC8A0CFFC) {
        result = 0;
    }
    return result;
}

void FUN_0013f67c(s32 enable) {
    if (enable) {
        D_006A3DD8.unk_3 = true;
        Sdk_AppletThrowIfFailed(FUN_0012f5f8(), __current_pc());
    } else if (D_006A3DD8.unk_3) {
        D_006A3DD8.unk_3 = false;
        SdkResult result(FUN_0012f660());
        if (result.value != (s32)0xD8A02A05 && result.value != (s32)0xD9001BF7) {
            Sdk_AppletThrowIfFailed(result, __current_pc());
        }
    }
}

SdkResult FUN_005d07fc(u32 appId) {
    FUN_0012f858(2);
    s32 previous = FUN_0013f418();
    if (previous) {
        FUN_0013f3c4(1);
    }
    SdkResult result(0);
    APPLET_REQUEST(result, APT_PreloadLibraryApplet(appId));
    Applet_Restore(previous);
    return result;
}

SdkResult FUN_005d0b24(u32 appId) {
    FUN_0012f858(4);
    s32 previous = FUN_0013f418();
    if (previous) {
        FUN_0013f3c4(1);
    }
    SdkResult result(0);
    APPLET_REQUEST(result, APT_PrepareToStartLibraryApplet(appId));
    Applet_Restore(previous);
    if (result.value == (s32)0xC8A0CFFC) {
        result = 0;
    }
    return result;
}
}
