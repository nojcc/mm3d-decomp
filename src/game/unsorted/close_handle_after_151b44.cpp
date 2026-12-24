/* armcc 5.04 b82 matched TU. */
/* The destructor at 0x5C718C (FUN_005c718c) calls FUN_00151b44, then closes the handle, when it is set, and clears it.
 * Written from the game's code. */
#include "unk_5c718c.h"

__svc(0x23) s32 Unk5C718C_CloseHandle(u32 handle);

Unk5C718C::~Unk5C718C() {
    FUN_00151b44(this);
    if (handle != 0) {
        Unk5C718C_CloseHandle(handle);
        handle = 0;
    }
}
