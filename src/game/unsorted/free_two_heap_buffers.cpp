/* armcc 5.04 b82 matched TU. */
/* FUN_005a0f08 (0x5A0F08): when the byte at +5 is set, frees the buffers at +0x18 and +0x1C from the heap at
 * DAT_0072f7f0 and clears them. Written from the game's code. */
#include "global.h"

typedef struct Unk5A0F08 {
    /* 0x0 */ char unk_0[0x5];
    /* 0x5 */ u8 unk_5;
    /* 0x6 */ char unk_6[0x12];
    /* 0x18 */ void* unk_18;
    /* 0x1C */ void* unk_1C;
} Unk5A0F08;

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_005a0f08(Unk5A0F08* self) {
    if (self->unk_5) {
        FUN_001dace8(DAT_0072f7f0, self->unk_18);
        self->unk_18 = NULL;
        FUN_001dace8(DAT_0072f7f0, self->unk_1C);
        self->unk_1C = NULL;
    }
}
}
