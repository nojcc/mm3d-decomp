// A span of time in nanoseconds, as svcSleepThread takes it, for the files in src/sdk/. Written from the game's code.
#ifndef MM3D_SDK_TIME_H
#define MM3D_SDK_TIME_H

#include "types.h"

extern "C" {
void FUN_00151b7c(s64 nanoseconds); // 0x151B7C: svcSleepThread
}

class SdkTimeSpan {
  public:
    SdkTimeSpan(s64 nanoseconds) : nanoseconds(nanoseconds) {
    }
    static SdkTimeSpan FromMilliSeconds(s64 milliseconds) {
        return SdkTimeSpan(milliseconds * 1000000);
    }

    /* 0x0 */ s64 nanoseconds;
};

inline void Sdk_Sleep(SdkTimeSpan span) {
    FUN_00151b7c(span.nanoseconds);
}

inline void Sdk_SleepMilliSeconds(s32 milliseconds) {
    Sdk_Sleep(SdkTimeSpan::FromMilliSeconds(milliseconds));
}

#endif
