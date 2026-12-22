/* armcc 5.04 b82 matched TU. */
/* FUN_00126cc0 (0x126CC0): frees the buffer at +4 into the heap at DAT_0072f7f0, when there is one, clears its first
 * two words and returns itself. Written from the game's code. */
#include "global.h"

typedef struct Unk126CC0 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ void* unk_4;
} Unk126CC0;

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

Unk126CC0* FUN_00126cc0(Unk126CC0* self) {
    if (self->unk_4 != NULL) {
        FUN_001dace8(DAT_0072f7f0, self->unk_4);
    }
    self->unk_4 = NULL;
    self->unk_0 = 0;
    return self;
}
}
