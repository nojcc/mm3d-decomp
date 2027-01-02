// Requests to the network daemon manager, ndm:u (docs/sdk.md), with libctru's names. Written from the game's code.
#ifndef MM3D_SDK_NDM_H
#define MM3D_SDK_NDM_H

#include "sdk/result.h"
#include "types.h"

extern "C" {
// The ndm:u session.
extern u32 D_006B09B4;

// 0x122B50
SdkResult NDMU_SuspendDaemons(u32 daemonMask);
}

#endif
