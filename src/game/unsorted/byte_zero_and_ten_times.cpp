/* armcc 5.04 b82 matched TU. */
/* FUN_005d442c (0x5D442C): clears the first byte and sets the float at +4 to ten times its argument. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5D442C {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ f32 unk_4;
} Unk5D442C;

extern "C" {

void FUN_005d442c(Unk5D442C* self, f32 value) {
    self->unk_0 = 0;
    self->unk_4 = value * 10.0f;
}
}
