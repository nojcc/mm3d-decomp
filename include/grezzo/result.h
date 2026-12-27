// A 32-bit result code: bit 31 is set when it is a failure, and the top five bits are its signed level.
#ifndef MM3D_RESULT_H
#define MM3D_RESULT_H

#include "global.h"

inline bool Result_IsFailure(s32 result) {
    return (result & 0x80000000) != 0;
}

// Always inlined, so the game has no copy of it. 19 placed functions need IsFailure
// (FUN_00162294 and the others that end on a failure, 0x5C600C and 0x60AEF0): each is 1 or 2 words off with the bit
// tested in place.
class Result {
  public:
    Result(s32 value) : value(value) {
    }
    bool IsFailure() const {
        return Result_IsFailure(value);
    }
    s32 GetLevel() const {
        if (value & 0x80000000) {
            return ((u32)value >> 27) - 32;
        }
        return (u32)value >> 27;
    }
    operator s32() const {
        return value;
    }

    /* 0x0 */ s32 value;
};

// Reports a failure with the pc, as a fatal error or through the applet functions' report.
static inline void FatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_00192e1c(result.value, pc);
    }
}

static inline void AppletFatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_0013caf0(result.value, pc);
    }
}

#endif
