/* armcc 5.04 b82 matched TU. */
/* FUN_001299ec (0x1299EC): stores its argument at +0x38 of the object at +0x9C of D_007B2700, when there is one.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk7B2700Sub {
    /* 0x0 */ char unk_0[0x38];
    /* 0x38 */ u32 unk_38;
} Unk7B2700Sub;

typedef struct Unk7B2700 {
    /* 0x0 */ char unk_0[0x9C];
    /* 0x9C */ Unk7B2700Sub* unk_9C;
} Unk7B2700;

extern "C" {

extern Unk7B2700 D_007B2700;

void FUN_001299ec(u32 value) {
    if (D_007B2700.unk_9C != NULL) {
        D_007B2700.unk_9C->unk_38 = value;
    }
}
}
