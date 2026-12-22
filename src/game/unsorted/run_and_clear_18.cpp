/* armcc 5.04 b82 matched TU. */
/* FUN_0016239c (0x16239C): runs FUN_0016241c on +0x18 and clears it, when it is set. Written from the game's code. */
#include "global.h"

typedef struct Unk16239C {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ void* unk_18;
} Unk16239C;

extern "C" {

void FUN_0016241c(void** p); // 0x16241C

void FUN_0016239c(Unk16239C* self) {
    if (self->unk_18 != NULL) {
        FUN_0016241c(&self->unk_18);
        self->unk_18 = NULL;
    }
}
}
