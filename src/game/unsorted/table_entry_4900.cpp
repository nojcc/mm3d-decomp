/* FUN_00198be8 (0x198BE8): in the table at a block's +0xC offset (a count, then 8-byte entries of a u16 type and an
 * offset from the table), the data of entry index when it is in range and of type 0x4900, else NULL (0x1805E8 and
 * 0x60CB10 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk198BE8Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u32 offset; // from the table's start
} Unk198BE8Entry;

typedef struct Unk198BE8Table {
    /* 0x0 */ u32 count;
    /* 0x4 */ Unk198BE8Entry entries[1];
} Unk198BE8Table;

typedef struct Unk198BE8 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 tableOffset;
} Unk198BE8;

extern "C" void* FUN_00198be8(Unk198BE8* self, u32 index) {
    Unk198BE8Table* table = (Unk198BE8Table*)((u8*)self + self->tableOffset);

    if (index < table->count) {
        if (table->entries[index].type == 0x4900) {
            return (u8*)table + table->entries[index].offset;
        }
    }
    return NULL;
}
