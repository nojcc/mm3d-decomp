// What the SDK does with a result it does not expect, for the files in src/sdk/ and what inlines it (docs/sdk.md). Each
// takes the pc of the caller (armcc's __current_pc) or none. Written from the game's code.
#ifndef MM3D_SDK_ERROR_H
#define MM3D_SDK_ERROR_H

#include "global.h"
#include "sdk/result.h"

extern "C" void FUN_0017a9c8(SdkResult result); // 0x17A9C8: ends on a failed result

// A fatal error report with the result and the pc.
inline void Sdk_ThrowIfFailed(SdkResult result, u32 pc) {
    if (SdkResult_Failed(result)) {
        FUN_00192e1c(result.value, pc);
    }
}

// The applet functions' report.
inline void Sdk_AppletThrowIfFailed(SdkResult result, u32 pc) {
    if (SdkResult_Failed(result)) {
        FUN_0013caf0(result.value, pc);
    }
}

inline void Sdk_FatalIfFailed(SdkResult result) {
    if (SdkResult_Failed(result)) {
        FUN_0017a9c8(result);
    }
}

inline void Sdk_PanicIfFailed(SdkResult result) {
    if (SdkResult_Failed(result)) {
        FUN_001622ec();
    }
}

#endif
