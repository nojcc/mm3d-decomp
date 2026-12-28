/* armcc 5.04 b82 matched TU. */
/* FUN_00115e1c (0x115E1C): gives the program's first two vertex attributes the names aPosition and aColor. Written
 * from the game's code. */
#include "global.h"

struct Unk115E1C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 program;
};

extern "C" {

void FUN_00115e1c(Unk115E1C* self) {
    FUN_001285a4(self->program, 0, "aPosition");
    FUN_001285a4(self->program, 1, "aColor");
}
}
