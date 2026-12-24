/* armcc 5.04 b82 matched TU. */
/* FUN_00131970 (0x131970): ends the frame's command list, and swaps the two lists. Written from the game's code. */
#include "global.h"

typedef struct Unk131970 {
    /* 0x00 */ s32 current;
    /* 0x04 */ u32 lists[2];
    /* 0x0C */ char unk_0C[0x8];
    /* 0x14 */ u32 longest;
} Unk131970;

extern "C" {

void FUN_00131970(Unk131970* self) {
    u32 size;

    FUN_001486e4();
    FUN_00136c28(0x202, &size);
    self->longest = self->longest >= size ? self->longest : size;
    nngxBindCmdlist(self->lists[1 - self->current]);
    FUN_001366b4();
    FUN_00148a14();
    FUN_00136b5c();
    nngxBindCmdlist(self->lists[self->current]);
}
}
