/* armcc 5.04 b82 matched TU. */
/* FUN_00191824 (0x191824): frees the buffers at +4 and +8 into the heap at DAT_0072f7f0 and clears both pointers.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk191824 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
    /* 0x8 */ void* unk_8;
} Unk191824;

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_00191824(Unk191824* self) {
    FUN_001dace8(DAT_0072f7f0, self->unk_4);
    FUN_001dace8(DAT_0072f7f0, self->unk_8);
    self->unk_4 = NULL;
    self->unk_8 = NULL;
}
}
