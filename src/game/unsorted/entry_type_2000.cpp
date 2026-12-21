/* FUN_0016a388 (0x16A388): the word at +8 of the first of three 12-byte entries from +0x14 whose type is 0x2000; with
 * none, the game reads through NULL. 0x16A348, 0x1804E0, 0x60C1C4 and 0x60C23C are the same for other types and
 * fields. The class has no header. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk16A388Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ void* unk_4;
    /* 0x8 */ void* unk_8;
} Unk16A388Entry; // size = 0xC

typedef struct Unk16A388 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk16A388Entry entries[3];
} Unk16A388;

extern "C" void* FUN_0016a388(Unk16A388* self) {
    Unk16A388Entry* entry;

    if (self->entries[0].type == 0x2000) {
        entry = &self->entries[0];
    } else if (self->entries[1].type == 0x2000) {
        entry = &self->entries[1];
    } else if (self->entries[2].type == 0x2000) {
        entry = &self->entries[2];
    } else {
        entry = NULL;
    }
    return entry->unk_8;
}
