/* armcc 5.04 b82 matched TU. */
/* FUN_003d2e18 (0x3D2E18): sets the byte at +0x544 of D_007781D8 to 5 unless the byte at +0x44 of D_007786D8 is 6.
 * FUN_004889b0 (0x4889B0): sets the byte at +0x544 of D_007781D8 to 5 when the actor's params are not 0x1FF and the
 * signed byte at +0x44 of D_007786D8 is positive. Written from the game's code. */
#include "global.h"

typedef struct Unk7786D8 {
    /* 0x0 */ char unk_0[0x44];
    /* 0x44 */ s8 unk_44;
} Unk7786D8;

typedef struct Unk7781D8 {
    /* 0x0 */ char unk_0[0x544];
    /* 0x544 */ u8 unk_544;
} Unk7781D8;

extern "C" {

extern Unk7786D8 D_007786D8;
extern Unk7781D8 D_007781D8;

void FUN_003d2e18(void) {
    if (D_007786D8.unk_44 != 6) {
        D_007781D8.unk_544 = 5;
    }
}

void FUN_004889b0(Actor* self) {
    if (self->params != 0x1FF && D_007786D8.unk_44 > 0) {
        D_007781D8.unk_544 = 5;
    }
}
}
