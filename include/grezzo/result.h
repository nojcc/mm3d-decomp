// A 32-bit result code: bit 31 is set when it is a failure, and the top five bits are its signed level.
#ifndef MM3D_RESULT_H
#define MM3D_RESULT_H

#include "global.h"

inline bool Result_IsFailure(s32 result) {
    return (result & 0x80000000) != 0;
}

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

#endif
