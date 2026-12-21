/* FUN_005f52f0 (0x5F52F0): stores a value at +0x184 of each of the seven objects pointed to from +0x170..+0x188 of an
 * object whose class has no header (callers 0x5A6FC0 and 0x5A7860). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

struct Unk5F52F0Part {
    /* 0x000 */ char unk_000[0x184];
    /* 0x184 */ s32 unk_184;
};

struct Unk5F52F0 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ Unk5F52F0Part* parts[7];
};

extern "C" void FUN_005f52f0(Unk5F52F0* self, s32 arg1) {
    s32 i;

    for (i = 0; i < 7; i++) {
        self->parts[i]->unk_184 = arg1;
    }
}
