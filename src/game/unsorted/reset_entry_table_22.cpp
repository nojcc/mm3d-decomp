/* armcc 5.04 b82 matched TU. */
/* FUN_00112400 (0x112400): clears the word and sets the byte to 3 in each of the 22 eight-byte entries from +4.
 * FUN_00112434 (0x112434): clears the word and sets the byte to 3 in each of the 22 eight-byte entries from +4.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk112400Entry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u8 unk_4;
} Unk112400Entry;

typedef struct Unk112400 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk112400Entry entries[22];
} Unk112400;

extern "C" {

void FUN_00112400(Unk112400* self) {
    s32 i;

    for (i = 0; i < 22; i++) {
        self->entries[i].unk_0 = 0;
        self->entries[i].unk_4 = 3;
    }
}

void FUN_00112434(Unk112400* self) {
    s32 i;

    for (i = 0; i < 22; i++) {
        self->entries[i].unk_0 = 0;
        self->entries[i].unk_4 = 3;
    }
}
}
