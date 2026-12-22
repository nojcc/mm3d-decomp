/* armcc 5.04 b82 matched TU. */
/* FUN_00132c2c (0x132C2C): stores its first argument at +4 and +8 and its second at +0. Written from the game's code.
 */
#include "global.h"

typedef struct Unk132C2C {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk132C2C;

extern "C" {

void FUN_00132c2c(Unk132C2C* self, u32 arg1, u32 arg2) {
    self->unk_4 = arg1;
    self->unk_0 = arg2;
    self->unk_8 = arg1;
}
}
