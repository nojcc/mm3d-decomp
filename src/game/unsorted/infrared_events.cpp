/* armcc 5.04 b82 matched TU. */
/* FUN_001cfd04 (0x1CFD04): gets the event to send on, and keeps it in place of the handle there.
 * FUN_001d55ac (0x1D55AC): gets the event to receive on, and keeps it in place of the handle there.
 * FUN_001d5d00 (0x1D5D00): gets the event for the connection's status, and keeps it in place
 * of the handle there. Written from the game's code. */
#include "global.h"
#include "grezzo/result.h"

__svc(0x23) s32 Unk1CFD04_CloseHandle(u32 handle);
static inline void FatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_00192e1c(result.value, pc);
    }
}

extern "C" {

void FUN_001cfd04(u32* handle) {
    u32 newHandle = 0;

    FatalIfFailed(IRUSER_GetSendEvent(&newHandle), __current_pc());
    if (*handle != 0) {
        Unk1CFD04_CloseHandle(*handle);
        *handle = 0;
    }
    *handle = newHandle;
}

void FUN_001d55ac(u32* handle) {
    u32 newHandle = 0;

    FatalIfFailed(IRUSER_GetReceiveEvent(&newHandle), __current_pc());
    if (*handle != 0) {
        Unk1CFD04_CloseHandle(*handle);
        *handle = 0;
    }
    *handle = newHandle;
}

void FUN_001d5d00(u32* handle) {
    u32 newHandle = 0;

    FatalIfFailed(IRUSER_GetConnectionStatusEvent(&newHandle), __current_pc());
    if (*handle != 0) {
        Unk1CFD04_CloseHandle(*handle);
        *handle = 0;
    }
    *handle = newHandle;
}
}
