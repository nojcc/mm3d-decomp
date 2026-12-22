/* armcc 5.04 b82 matched TU. */
/* FUN_00193494 (0x193494): stores its second argument in the byte at +0x26, then calls FUN_00162ee4 with D_007C92B8.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk193494 {
    /* 0x0 */ char unk_0[0x26];
    /* 0x26 */ u8 unk_26;
} Unk193494;

extern "C" {

extern char D_007C92B8;
void FUN_00162ee4(void* arg0); // 0x162EE4

void FUN_00193494(Unk193494* self, u8 value) {
    self->unk_26 = value;
    FUN_00162ee4(&D_007C92B8);
}
}
