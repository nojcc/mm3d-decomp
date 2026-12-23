/* armcc 5.04 b82 matched TU. */
/* FUN_00114fac (0x114FAC): sets the float at +0x48, reporting a negative one. Written from the game's code. */
#include "grezzo/class_0063b314.h"

typedef struct Unk114FAC {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
} Unk114FAC;

extern "C" {

void FUN_00114fac(Unk114FAC* self, f32 value) {
    if (value < 0.0f) {
        FUN_001622ec();
    }
    self->unk_48 = value;
}
}
