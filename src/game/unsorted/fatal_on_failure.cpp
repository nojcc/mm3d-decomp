/* armcc 5.04 b82 matched TU. */
/* Calls a function and passes a failure (bit 31 of its result, tested by Result::IsFailure) on to FUN_001622ec. No
 * assert string names the file. Written from the game's code. */
#include "global.h"
#include "grezzo/result.h"

__svc(0x23) s32 UnkFatalOnFailure_CloseHandle(u32 handle);

extern "C" {

void FUN_00162294(u16* steps, u32 hours, s64 start) {
    if (Result(PTMU_GetStepHistory(steps, hours, start)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001635a0(u8 rotation) {
    if (Result(Y2RU_SetRotation(rotation)).IsFailure()) {
        FUN_001622ec();
    }
}

#ifdef NON_MATCHING
// About 4 words off. It matches with the call in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_001635bc(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Y2RU_SetSendingU(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}
#endif

#ifdef NON_MATCHING
// About 4 words off. It matches with the call in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_001635f8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Y2RU_SetSendingV(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}
#endif

#ifdef NON_MATCHING
// About 4 words off. It matches with the call in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_00163634(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Y2RU_SetSendingY(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}
#endif

#ifdef NON_MATCHING
// About 4 words off. It matches with the call in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_00163670(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Y2RU_SetReceiving(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}
#endif

void FUN_001636ac(u16 lines) {
    if (Result(Y2RU_SetInputLines(lines)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001636c8(u8 format) {
    if (Result(Y2RU_SetInputFormat(format)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001636e4(void) {
    if (Result(Y2RU_StopConversion()).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_00163700(u8 format) {
    if (Result(Y2RU_SetOutputFormat(format)).IsFailure()) {
        FUN_001622ec();
    }
}

s8 Y2RU_IsBusyConversion_ByValue(void) {
    s8 out;

    if (Result(Y2RU_IsBusyConversion(&out)).IsFailure()) {
        FUN_001622ec();
    }
    return out;
}

void FUN_00163760(u8 alignment) {
    if (Result(Y2RU_SetBlockAlignment(alignment)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_0016377c(u16 width) {
    if (Result(Y2RU_SetInputLineWidth(width)).IsFailure()) {
        FUN_001622ec();
    }
}

void Y2RU_GetTransferEndEvent_ToEvent(u32* handle) {
    u32 newHandle = 0;

    if (Result(Y2RU_GetTransferEndEvent(&newHandle)).IsFailure()) {
        FUN_001622ec();
    }
    if (*handle != 0) {
        UnkFatalOnFailure_CloseHandle(*handle);
        *handle = 0;
    }
    *handle = newHandle;
}

void FUN_001637d8(u8 coefficient) {
    if (Result(Y2RU_SetStandardCoefficient(coefficient)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001637f4(bool enable) {
    if (Result(Y2RU_SetTransferEndInterrupt(enable)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_00163810(u16 alpha) {
    if (Result(Y2RU_SetAlpha(alpha)).IsFailure()) {
        FUN_001622ec();
    }
}
}
