/* armcc 5.04 b82 matched TU. */
/* FUN_0014f43c (0x14F43C): clears the halfwords at +2 and +0. Written from the game's code. */
#include "global.h"

typedef struct Unk14F43C {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 unk_2;
} Unk14F43C;

extern "C" {

void FUN_0014f43c(Unk14F43C* self) {
    self->unk_2 = 0;
    self->unk_0 = 0;
}
}
