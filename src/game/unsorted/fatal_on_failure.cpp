/* armcc 5.04 b82 matched TU. */
/* Calls a function and passes a failure (bit 31 of its result, tested by Result::IsFailure) on to FUN_001622ec. No
 * assert string names the file. Written from the game's code. */
#include "global.h"
#include "grezzo/result.h"

__svc(0x23) s32 UnkFatalOnFailure_CloseHandle(u32 handle);

extern "C" {

void FUN_00162294(void) {
    if (Result(PTMU_GetStepHistory()).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001635a0(void) {
    if (Result(Y2RU_SetRotation()).IsFailure()) {
        FUN_001622ec();
    }
}

static inline s32 Call1635BC(u32 handle, s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return Y2RU_SetSendingU(handle, arg0, arg1, arg2, arg3);
}

void FUN_001635bc(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Call1635BC(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}

static inline s32 Call1635F8(u32 handle, s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return Y2RU_SetSendingV(handle, arg0, arg1, arg2, arg3);
}

void FUN_001635f8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Call1635F8(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}

static inline s32 Call163634(u32 handle, s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return Y2RU_SetSendingY(handle, arg0, arg1, arg2, arg3);
}

void FUN_00163634(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Call163634(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}

static inline s32 Call163670(u32 handle, s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return Y2RU_SetReceiving(handle, arg0, arg1, arg2, arg3);
}

void FUN_00163670(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (Result(Call163670(D_006306F0, arg0, arg1, arg2, arg3)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001636ac(void) {
    if (Result(Y2RU_SetInputLines()).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001636c8(void) {
    if (Result(Y2RU_SetInputFormat()).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001636e4(void) {
    if (Result(Y2RU_StopConversion()).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_00163700(void) {
    if (Result(Y2RU_SetOutputFormat()).IsFailure()) {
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

void FUN_00163760(void) {
    if (Result(Y2RU_SetBlockAlignment()).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_0016377c(void) {
    if (Result(Y2RU_SetInputLineWidth()).IsFailure()) {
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

void FUN_001637d8(void) {
    if (Result(Y2RU_SetStandardCoefficient()).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_001637f4(bool enable) {
    if (Result(Y2RU_SetTransferEndInterrupt(enable)).IsFailure()) {
        FUN_001622ec();
    }
}

void FUN_00163810(void) {
    if (Result(Y2RU_SetAlpha()).IsFailure()) {
        FUN_001622ec();
    }
}
}
