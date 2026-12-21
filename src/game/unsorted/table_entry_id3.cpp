/* FUN_001bd4cc (0x1BD4CC): for an id whose top byte is 3, the data of entry (id & 0xFFFFFF) of the table at a block's
 * +0x14 offset (a count, then 8-byte entries whose second word is an offset from the table), else NULL (0x199244 and
 * 0x199350 call it). FUN_001bd508 (0x1BD508) does the same, without the top-byte test, for the table at the block's
 * +0x34 offset (0x1BD798 and 0x60CE64 call it), and FUN_001bd534 (0x1BD534) for a top byte of 2 and the table at
 * the block's +0xC offset (0x1992D8 and 0x199350 call it). The block's type has no header. Written from the game's
 * code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk1BD4CCEntry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 offset; // from the table's start
} Unk1BD4CCEntry;

typedef struct Unk1BD4CCTable {
    /* 0x0 */ u32 count;
    /* 0x4 */ Unk1BD4CCEntry entries[1];
} Unk1BD4CCTable;

typedef struct Unk1BD4CC {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ u32 table0Offset;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ u32 tableOffset;
    /* 0x18 */ char unk_18[0x1C];
    /* 0x34 */ u32 table2Offset;
} Unk1BD4CC;

extern "C" void* FUN_001bd4cc(Unk1BD4CC* self, u32 id) {
    Unk1BD4CCTable* table;
    u32 index;

    if ((id >> 24) != 3) {
        return NULL;
    }
    table = (Unk1BD4CCTable*)((u8*)self + self->tableOffset);
    index = id & 0xFFFFFF;
    if (index >= table->count) {
        return NULL;
    }
    return (u8*)table + table->entries[index].offset;
}

extern "C" void* FUN_001bd508(Unk1BD4CC* self, u32 id) {
    Unk1BD4CCTable* table = (Unk1BD4CCTable*)((u8*)self + self->table2Offset);
    u32 index = id & 0xFFFFFF;

    if (index >= table->count) {
        return NULL;
    }
    return (u8*)table + table->entries[index].offset;
}

extern "C" void* FUN_001bd534(Unk1BD4CC* self, u32 id) {
    Unk1BD4CCTable* table;
    u32 index;

    if ((id >> 24) != 2) {
        return NULL;
    }
    table = (Unk1BD4CCTable*)((u8*)self + self->table0Offset);
    index = id & 0xFFFFFF;
    if (index >= table->count) {
        return NULL;
    }
    return (u8*)table + table->entries[index].offset;
}
