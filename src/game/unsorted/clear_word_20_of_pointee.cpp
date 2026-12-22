/* armcc 5.04 b82 matched TU. */
/* FUN_0017bf50 (0x17BF50): clears the word at +0x20 of the object its argument points to, when there is one. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk17BF50Sub {
    /* 0x0 */ char unk_0[0x20];
    /* 0x20 */ u32 unk_20;
} Unk17BF50Sub;

typedef struct Unk17BF50 {
    /* 0x0 */ Unk17BF50Sub* unk_0;
} Unk17BF50;

extern "C" {

void FUN_0017bf50(Unk17BF50* self) {
    if (self->unk_0 != NULL) {
        self->unk_0->unk_20 = 0;
    }
}
}
