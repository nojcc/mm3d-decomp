/* armcc 5.04 b82 matched TU. */
/* FUN_005dca2c (0x5DCA2C): sets the float at +0x20 to a thousand times its argument. Written from the game's code. */
#include "global.h"

typedef struct Unk5DCA2C {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ f32 unk_20;
} Unk5DCA2C;

extern "C" {

void FUN_005dca2c(Unk5DCA2C* self, f32 value) {
    self->unk_20 = value * 1000.0f;
}
}
