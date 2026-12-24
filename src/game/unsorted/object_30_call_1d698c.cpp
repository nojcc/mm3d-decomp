/* armcc 5.04 b82 matched TU. */
/* FUN_001d0f8c (0x1D0F8C): calls FUN_001d698c with the object at +0x30, 0 and its two arguments when there is one.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1D0F8C {
    /* 0x0 */ char unk_0[0x30];
    /* 0x30 */ void* unk_30;
} Unk1D0F8C;

extern "C" {

void FUN_001d698c(void* p, s32 c, void* a, u32 b); // 0x1D698C

void FUN_001d0f8c(Unk1D0F8C* self, void* a, u32 b) {
    if (self->unk_30 != NULL) {
        FUN_001d698c(self->unk_30, 0, a, b);
    }
}
}
