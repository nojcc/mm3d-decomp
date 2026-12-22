/* armcc 5.04 b82 matched TU. */
/* FUN_003c9434 (0x3C9434): lowers the halfword at +0x46 of its third argument by 13, to no less than 0, while the
 * halfword at +0x5C is below 15. Written from the game's code. */
#include "global.h"

typedef struct Unk3C9434 {
    /* 0x0 */ char unk_0[0x46];
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ char unk_48[0x14];
    /* 0x5C */ s16 unk_5C;
} Unk3C9434;

extern "C" {

void FUN_003c9434(void* arg0, void* arg1, Unk3C9434* self) {
    if (self->unk_5C < 15) {
        self->unk_46 -= 13;
        if (self->unk_46 < 0) {
            self->unk_46 = 0;
        }
    }
}
}
