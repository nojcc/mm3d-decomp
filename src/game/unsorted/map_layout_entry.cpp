/* FUN_005fb378 (0x5FB378): an entry (0x58 bytes each) of the Map screen's layout at MapScreen+0x24, whose class has
 * no header: 8 and 9 are the entries at +0x8C of the objects at +0x448 and +0x44C, the rest its own entries from
 * +0x178. MenuMapState.cpp's code calls it. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk5FB378Entry {
    /* 0x00 */ char unk_00[0x58];
} Unk5FB378Entry; // size = 0x58

typedef struct Unk5FB378Other {
    /* 0x00 */ char unk_00[0x8C];
    /* 0x8C */ Unk5FB378Entry entry;
} Unk5FB378Other;

typedef struct Unk5FB378 {
    /* 0x000 */ char unk_000[0x178];
    /* 0x178 */ Unk5FB378Entry entries[8];
    /* 0x438 */ char unk_438[0x10];
    /* 0x448 */ Unk5FB378Other* unk_448;
    /* 0x44C */ Unk5FB378Other* unk_44C;
} Unk5FB378;

extern "C" Unk5FB378Entry* FUN_005fb378(Unk5FB378* self, s32 index) {
    if (index == 8) {
        return &self->unk_448->entry;
    }
    if (index == 9) {
        return &self->unk_44C->entry;
    }
    return &self->entries[index];
}
