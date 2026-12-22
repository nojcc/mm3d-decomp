/* armcc 5.04 b82 matched TU. */
/* FUN_0060ed88 (0x60ED88): the address entry N of the table at +0x14 gives the offset of, from that table, or NULL past
 * its count. Written from the game's code. */
#include "global.h"

typedef struct Unk60ED88Entry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 offset;
} Unk60ED88Entry;

typedef struct Unk60ED88Table {
    /* 0x0 */ u32 count;
    /* 0x4 */ Unk60ED88Entry entries[1];
} Unk60ED88Table;

typedef struct Unk60ED88 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk60ED88Table table;
} Unk60ED88;

extern "C" {

void* FUN_0060ed88(Unk60ED88* self, u32 index) {
    Unk60ED88Table* table = &self->table;

    if (table->count <= index) {
        return NULL;
    }
    return (u8*)table + table->entries[index].offset;
}
}
