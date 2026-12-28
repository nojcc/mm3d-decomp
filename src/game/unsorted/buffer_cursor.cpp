/* armcc 5.04 b82 matched TU. */
/* FUN_004688cc (0x4688CC): stores the address of the next entry, the word at +0 plus the word at +8, through its
 * second argument and returns 1, or returns 0 when the words at +4 and +8 are equal. FUN_004e6584 (0x4E6584): adds
 * its argument to the word at +8 and returns 1 when the words at +4 and +8 leave room for it, else returns 0.
 * FUN_0043a8e4 (0x43A8E4): returns the word at +8, the position in the block, as a signed 64-bit value; it is slot 5
 * of the function table at 0x61FC0C. Written from the game's code. */
#include "global.h"

typedef struct Unk4688CC {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk4688CC;

typedef struct Unk4E6584 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk4E6584;

extern "C" {

bool FUN_004688cc(Unk4688CC* self, u32* out) {
    if (self->unk_4 == self->unk_8) {
        return false;
    }
    *out = self->unk_0 + self->unk_8;
    return true;
}

bool FUN_004e6584(Unk4E6584* self, u32 size) {
    if (self->unk_4 - self->unk_8 < size) {
        return false;
    }
    self->unk_8 += size;
    return true;
}

s64 FUN_0043a8e4(Unk4688CC* self) {
    return self->unk_8;
}
}
