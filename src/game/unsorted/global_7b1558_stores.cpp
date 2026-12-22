/* armcc 5.04 b82 matched TU. */
/* FUN_004ec7ac (0x4EC7AC): stores its second argument at +0x2C of D_007B1558 for 0x20000 or at +0x58 for 0x30000.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk7B1558 {
    /* 0x0 */ char unk_0[0x2C];
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ char unk_30[0x28];
    /* 0x58 */ u32 unk_58;
} Unk7B1558;

extern "C" {

extern Unk7B1558 D_007B1558;

void FUN_004ec7ac(s32 id, u32 value) {
    if (id == 0x20000) {
        D_007B1558.unk_2C = value;
    } else if (id == 0x30000) {
        D_007B1558.unk_58 = value;
    }
}
}
