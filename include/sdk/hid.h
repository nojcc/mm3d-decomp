// The input service's session, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_HID_H
#define MM3D_SDK_HID_H

#include "global.h"

extern "C" {
extern u32 D_006B0838;             // the hid:USER session
s32 HIDUSER_EnableGyroscope(void); // 0x114AF0

// 0x114A78
s32 HIDUSER_GetHandles(u32* sharedMemory, u32* pad0Event, u32* pad1Event, u32* accelerometerEvent, u32* gyroscopeEvent,
                       u32* debugPadEvent);
}

#endif
