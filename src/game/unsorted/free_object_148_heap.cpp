/* armcc 5.04 b82 matched TU. */
/* FUN_0011ee20 (0x11EE20): calls FUN_001338a8 on the object at +0x148, frees it into the heap at DAT_0072f7f0 and
 * clears the pointer. Written from the game's code. */
#include "global.h"

typedef struct Unk11EE20 {
    /* 0x0 */ char unk_0[0x148];
    /* 0x148 */ void* unk_148;
} Unk11EE20;

extern "C" {

void FUN_001338a8(void* p);               // 0x1338A8
void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_0011ee20(Unk11EE20* self) {
    FUN_001338a8(self->unk_148);
    FUN_001dace8(DAT_0072f7f0, self->unk_148);
    self->unk_148 = NULL;
}
}
