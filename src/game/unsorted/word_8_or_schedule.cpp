/* armcc 5.04 b82 matched TU. */
/* FUN_00135f20 (0x135F20): whether the word at +8 is set, or else the first word of FUN_0018efd0's schedule data.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk135F20 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
} Unk135F20;

extern "C" {

bool FUN_00135f20(Unk135F20* self) {
    if (self->unk_8 != 0) {
        return true;
    }
    if (*(u32*)FUN_0018efd0() != 0) {
        return true;
    }
    return false;
}
}
