/* armcc 5.04 b82 matched TU. */
/* FUN_001659fc (0x1659FC): calls FUN_0017c73c when the byte at +0x15 is set and FUN_00151b44, then closes the handle at
 * +0x0, when it is set, and clears it; returns its argument. Written from the game's code. */
#include "global.h"

__svc(0x23) s32 Unk1659FC_CloseHandle(u32 handle);

typedef struct Unk1659FC {
    /* 0x00 */ u32 handle;
    /* 0x04 */ char unk_04[0x11];
    /* 0x15 */ u8 unk_15;
} Unk1659FC;

extern "C" {

void FUN_0017c73c(Unk1659FC* self); // 0x17C73C
void FUN_00151b44(Unk1659FC* self); // 0x151B44

Unk1659FC* FUN_001659fc(Unk1659FC* self) {
    if (self->unk_15) {
        FUN_0017c73c(self);
    }
    FUN_00151b44(self);
    if (self->handle != 0) {
        Unk1659FC_CloseHandle(self->handle);
        self->handle = 0;
    }
    return self;
}
}
