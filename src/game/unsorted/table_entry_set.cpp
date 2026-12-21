/* armcc 5.04 b82 matched TU. */
/* FUN_001b3ba4 (0x1B3BA4): fills entry [row][column] of a table of 0x18-byte entries, five per row, at +0x5EC: a
 * float at +0x8, a word at +0x4, and 1 in the byte at +0x0 (callers 0x120940, 0x1918DC and FUN_00239034). Where the
 * table begins is read off the stores. Written from the game's code: no zeldaret counterpart. No assert string names
 * the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk1B3BA4Entry {
    /* 0x00 */ u8 isSet;
    /* 0x04 */ s32 value;
    /* 0x08 */ f32 weight;
    /* 0x0C */ char unk_0C[0xC];
} Unk1B3BA4Entry; // size = 0x18

typedef struct Unk1B3BA4 {
    /* 0x000 */ char unk_000[0x5EC];
    /* 0x5EC */ Unk1B3BA4Entry entries[1][5];
} Unk1B3BA4;

extern "C" void FUN_001b3ba4(Unk1B3BA4* self, s32 row, s32 column, s32 value, f32 weight) {
    self->entries[row][column].weight = weight;
    self->entries[row][column].value = value;
    self->entries[row][column].isSet = true;
}
