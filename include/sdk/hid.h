// The input service's session, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_HID_H
#define MM3D_SDK_HID_H

#include "global.h"

extern "C" {
extern u32 D_006B0838;             // the hid:USER session
s32 HIDUSER_EnableGyroscope(void); // 0x114AF0
}

#endif
