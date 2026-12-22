/* armcc 5.04 b82 matched TU. */
/* FUN_0046bb44 (0x46BB44): clears the word at +0x12C of the object at +0x128, when there is one. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk46BB44Sub {
    /* 0x0 */ char unk_0[0x12C];
    /* 0x12C */ u32 unk_12C;
} Unk46BB44Sub;

typedef struct Unk46BB44 {
    /* 0x0 */ char unk_0[0x128];
    /* 0x128 */ Unk46BB44Sub* unk_128;
} Unk46BB44;

extern "C" {

void FUN_0046bb44(Unk46BB44* self) {
    if (self->unk_128 != NULL) {
        self->unk_128->unk_12C = 0;
    }
}
}
