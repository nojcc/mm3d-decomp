/* armcc 5.04 b82 matched TU. */
/* FUN_001cb5f4 (0x1CB5F4): ends the infrared connection: finalizes the service, releases its shared memory and closes
 * its handle, reporting each failure with the pc. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063acdc.h"
#include "grezzo/result.h"
#include "unk_6b0970.h"

__svc(0x23) s32 Unk1CB5F4_CloseHandle(u32 handle);

static inline void FatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_00192e1c(result.value, pc);
    }
}

extern "C" {

s32 FUN_001cb5f4(void) {
    if (!D_006B0970.initialized) {
        return 0xD8210FF8;
    }
    FatalIfFailed(IRUSER_FinalizeIrNop(), __current_pc());
    FUN_001c1254(&D_007C9088);
    FatalIfFailed(Unk1CB5F4_CloseHandle(D_006B09B0), __current_pc());
    FatalIfFailed(FUN_001c1af8(), __current_pc());
    D_006B0970.initialized = false;
    return 0;
}
}
