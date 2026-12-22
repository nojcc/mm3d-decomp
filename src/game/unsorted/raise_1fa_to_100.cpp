/* armcc 5.04 b82 matched TU. */
/* FUN_0025f534 (0x25F534): raises the byte at +0x1FA by 3, to at most 100, while it is below 100. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk25F534 {
    /* 0x0 */ char unk_0[0x1FA];
    /* 0x1FA */ u8 unk_1FA;
} Unk25F534;

extern "C" {

void FUN_0025f534(Unk25F534* self) {
    if (self->unk_1FA < 100) {
        self->unk_1FA += 3;
        if (self->unk_1FA > 100) {
            self->unk_1FA = 100;
        }
    }
}
}
