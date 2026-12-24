/* RVCT 4.1 b1049 matched TU. */
/* Turns the cameras off and on again (docs/sdk.md). No assert string names the file, so the name is a placeholder.
 * Written from the game's code. */
#include "sdk/camera.h"

typedef struct CameraState {
    /* 0x0 */ bool isOpen;
    /* 0x1 */ u8 cameras; // the ones FUN_0013fcd8 turned off
} CameraState;            // size 0x2

extern "C" {

extern CameraState D_006A4550;

SdkResult FUN_0013fcd8(void) {
    u8 active;
    u8 sleeping;

    if (!D_006A4550.isOpen) {
        return 0;
    }
    SdkResult result(FUN_00154e5c(&active));
    if (result.IsFailure()) {
        return result;
    }
    result = FUN_00154de4(&sleeping);
    if (result.IsFailure()) {
        return result;
    }
    D_006A4550.cameras = active | sleeping;
    result = FUN_00154e98(0);
    if (result.value == (s32)0xC9405001) {
        result = FUN_00154e20(0);
    }
    return result;
}

void FUN_0013fd48(void) {
    if (D_006A4550.isOpen) {
        SdkResult result(FUN_00154e98(D_006A4550.cameras));
        if (result.value == (s32)0xC9405001) {
            FUN_00154e20(D_006A4550.cameras);
        }
    }
}
}
