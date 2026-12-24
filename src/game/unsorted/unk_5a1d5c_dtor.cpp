/* armcc 5.04 b82 matched TU. */
/* FUN_005a1d5c (0x5A1D5C): the destructor of an object with two 0x9C-byte members at +4: only theirs. Written from
 * the game's code. */
#include "global.h"

struct Unk161570 {
    ~Unk161570(); // 0x161570

    /* 0x00 */ char unk_00[0x9C];
}; // size = 0x9C

struct Unk5A1D5C {
    ~Unk5A1D5C();

    /* 0x000 */ s32 unk_000;
    /* 0x004 */ Unk161570 unk_004[2];
};

Unk5A1D5C::~Unk5A1D5C() {
}
