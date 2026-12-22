/* armcc 5.04 b82 matched TU. */
/* FUN_005c713c (0x5C713C): closes the handle in its first word, when it is set, and clears it; returns its argument.
 * FUN_005c7164 (0x5C7164): closes the handle in its first word, when it is set, and clears it; returns its argument.
 * Written from the game's code. */
#include "global.h"

__svc(0x23) s32 Unk5C713C_CloseHandle(u32 handle);

typedef struct Unk5C713C {
    /* 0x0 */ u32 handle;
} Unk5C713C;

extern "C" {

Unk5C713C* FUN_005c713c(Unk5C713C* self) {
    if (self->handle != 0) {
        Unk5C713C_CloseHandle(self->handle);
        self->handle = 0;
    }
    return self;
}

Unk5C713C* FUN_005c7164(Unk5C713C* self) {
    if (self->handle != 0) {
        Unk5C713C_CloseHandle(self->handle);
        self->handle = 0;
    }
    return self;
}
}
