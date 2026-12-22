/* armcc 5.04 b82 matched TU. */
/* FUN_005c718c (0x5C718C): calls FUN_00151b44, then closes the handle at +0x0, when it is set, and clears it; returns
 * its argument. Written from the game's code. */
#include "global.h"

__svc(0x23) s32 Unk5C718C_CloseHandle(u32 handle);

typedef struct Unk5C718C {
    /* 0x0 */ u32 handle;
} Unk5C718C;

extern "C" {

void FUN_00151b44(Unk5C718C* self); // 0x151B44

Unk5C718C* FUN_005c718c(Unk5C718C* self) {
    FUN_00151b44(self);
    if (self->handle != 0) {
        Unk5C718C_CloseHandle(self->handle);
        self->handle = 0;
    }
    return self;
}
}
