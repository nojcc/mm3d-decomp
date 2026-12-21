/* FUN_001bd448 (0x1BD448): the address, from the start of a block, at the offset in the first of two 12-byte entries
 * from +0x14 whose type is 0x6800; with none, the game reads through NULL (0x194668 and 0x1CC048 call it). The
 * block's type has no header. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk1BD448Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ s32 offset;
    /* 0x8 */ char unk_8[0x4];
} Unk1BD448Entry; // size = 0xC

typedef struct Unk1BD448 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk1BD448Entry entries[2];
} Unk1BD448;

extern "C" void* FUN_001bd448(Unk1BD448* self) {
    Unk1BD448Entry* entry;

    if (self->entries[0].type == 0x6800) {
        entry = &self->entries[0];
    } else if (self->entries[1].type == 0x6800) {
        entry = &self->entries[1];
    } else {
        entry = NULL;
    }
    return (char*)self + entry->offset;
}
