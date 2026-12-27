// The SDK's 32-bit result code, for the files in src/sdk/. Bit 31 is set when it is a failure (libctru's R_FAILED
// tests the same bit). Written from the game's code.
//
// The code tests the bit in two ways, and RVCT 4.1 gives each from a different depth of inline functions
// (docs/sdk.md, "The compiler"):
//   IsFailure()          and r1, r0, #0x80000000 / cmp r1, #0    a request that returns its result
//   SdkResult_Failed()   lsrs r1, r0, #31                        a caller that reports the failure
// Both are always inlined, so the game has no copies of them; 11 placed functions need each, among them 0x12DB88 and
// 0x12DC04 (IsFailure), and 0x1D016C and 0x13F67C (SdkResult_Failed).
// grezzo/result.h is the game's own, for armcc 5.04.
#ifndef MM3D_SDK_RESULT_H
#define MM3D_SDK_RESULT_H

#include "types.h"

class SdkResult {
  public:
    SdkResult(s32 value) : value(value) {
    }
    bool IsFailure() const {
        return (value & 0x80000000) != 0;
    }
    // Bits 27 to 31, signed.
    s32 GetLevel() const {
        if (value & 0x80000000) {
            return (s32)((u32)value >> 27) - 32;
        }
        return (u32)value >> 27;
    }

    /* 0x0 */ s32 value;
};

inline bool SdkResult_IsFailure(SdkResult result) {
    return result.IsFailure();
}

inline bool SdkResult_Failed(SdkResult result) {
    return SdkResult_IsFailure(result);
}

#endif
