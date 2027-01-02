// The infrared service's functions, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_INFRARED_H
#define MM3D_SDK_INFRARED_H

#include "global.h"
#include "sdk/result.h"

// The result of a check on the connection, for the infrared functions' own use. FUN_001d016c matches only with a class
// of its own here, not with SdkResult.
class InfraredResult : public SdkResult {
  public:
    InfraredResult(s32 value) : SdkResult(value) {
    }
    InfraredResult(const SdkResult& other) : SdkResult(other.value) {
    }
};

extern "C" {
SdkResult IRUSER_SendIrNop(const void* buffer, s32 size);
SdkResult FUN_001d9588(const void* buffer, s32 size); // 0x1D9588: probably IRUSER_SendIrNopLarge
SdkResult IRUSER_ReleaseReceivedData(s32 count);
SdkResult IRUSER_Disconnect(void);                    // 0x151700
s32 FUN_00151760(void);                               // 0x151760
s32 FUN_00151790(void);                               // 0x151790
SdkResult FUN_001d016c(void);                         // 0x1D016C
SdkResult FUN_001d5d44(const void* buffer, s32 size); // 0x1D5D44
}

#endif
