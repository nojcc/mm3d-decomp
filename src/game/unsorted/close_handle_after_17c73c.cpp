/* armcc 5.04 b82 matched TU. */
/* FUN_001659fc (0x1659FC): calls FUN_0017c73c when the byte at +0x15 is set and FUN_00151b44, then closes the handle at
 * +0x0, when it is set, and clears it; returns its argument. Written from the game's code. */
#include "unk_5c718c.h"

__svc(0x23) s32 Unk1659FC_CloseHandle(u32 handle);

typedef struct Unk1659FC {
    /* 0x00 */ Unk5C718C base;
    /* 0x08 */ char unk_08[0xD];
    /* 0x15 */ u8 unk_15;
} Unk1659FC;

extern "C" {

void FUN_0017c73c(Unk1659FC* self); // 0x17C73C

Unk1659FC* FUN_001659fc(Unk1659FC* self) {
    if (self->unk_15) {
        FUN_0017c73c(self);
    }
    FUN_00151b44(&self->base);
    if (self->base.handle != 0) {
        Unk1659FC_CloseHandle(self->base.handle);
        self->base.handle = 0;
    }
    return self;
}
}
