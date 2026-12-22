/* armcc 5.04 b82 matched TU. */
/* FUN_00162ec0 (0x162EC0): stores its second argument, clamped to 2 to 3, in the halfword at +0x32 and hands it to
 * FUN_0017b0c4 with D_007C1754. Written from the game's code. */
#include "global.h"

typedef struct Unk162EC0 {
    /* 0x0 */ char unk_0[0x32];
    /* 0x32 */ s16 unk_32;
} Unk162EC0;

extern "C" {

extern char D_007C1754;
void FUN_0017b0c4(void* p, s32 value); // 0x17B0C4

void FUN_00162ec0(Unk162EC0* self, s32 value) {
    if (value < 2) {
        value = 2;
    } else if (value > 3) {
        value = 3;
    }
    self->unk_32 = value;
    FUN_0017b0c4(&D_007C1754, value);
}
}
