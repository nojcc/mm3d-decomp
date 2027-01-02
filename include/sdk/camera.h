// The camera service's functions, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_CAMERA_H
#define MM3D_SDK_CAMERA_H

#include "sdk/result.h"
#include "types.h"

extern "C" {
// The session of the camera service, which the requests use.
extern u32 D_006B094C;

SdkResult FUN_0013fcd8(void);        // 0x13FCD8
void FUN_0013fd48(void);             // 0x13FD48
SdkResult FUN_00154de4(u8* cameras); // 0x154DE4: probably CAMU_GetSleepCamera
SdkResult FUN_00154e20(u8 cameras);  // 0x154E20: probably CAMU_SetSleepCamera
SdkResult FUN_00154e5c(u8* cameras); // 0x154E5C: probably CAMU_GetActivatedCamera
SdkResult FUN_00154e98(u8 cameras);  // 0x154E98: probably CAMU_Activate
}

#endif
