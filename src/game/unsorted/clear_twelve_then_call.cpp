/* armcc 5.04 b82 matched TU. */
/* FUN_00162990 (0x162990): clears its three groups of four bytes, then hands what FUN_001b466c returns to FUN_001629d4.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk162990 {
    /* 0x0 */ u8 values[3][4];
} Unk162990;

extern "C" {

void FUN_00162990(Unk162990* self) {
    self->values[0][0] = 0;
    self->values[1][0] = 0;
    self->values[2][0] = 0;
    self->values[0][2] = 0;
    self->values[1][2] = 0;
    self->values[2][2] = 0;
    self->values[0][1] = 0;
    self->values[1][1] = 0;
    self->values[2][1] = 0;
    self->values[0][3] = 0;
    self->values[1][3] = 0;
    self->values[2][3] = 0;
    FUN_001629d4(FUN_001b466c());
}
}
