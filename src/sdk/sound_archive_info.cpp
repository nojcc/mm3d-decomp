/* RVCT 4.1 b1049 matched TU. */
/* The sound archive's block of information (include/sdk/sound_archive.h): its lookups by id, and the kind and the data
 * of the entries they return. No assert string names the file, so the name is a placeholder. Written from the game's
 * code. */
#include "sdk/sound_archive.h"

extern "C" {

s32 FUN_00199118(Unk198DE0Ref ref) {
    switch (ref.entry->kind) {
        case 0x2201:
            return 2;
        case 0x2202:
            return 3;
        case 0x2203:
            return 1;
        default:
            return 0;
    }
}

void* FUN_001bd4cc(Unk1BD4CC* self, u32 id) {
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

Unk1BD508Ref FUN_001bd508(Unk1BD4CC* self, u32 id) {
    Unk1BD4CCTable* table = (Unk1BD4CCTable*)((u8*)self + self->table2Offset);
    u32 index = id & 0xFFFFFF;
    Unk1BD508Ref ref;

    if (index >= table->count) {
        ref.entry = NULL;
    } else {
        ref.entry = (Unk1BD508*)((u8*)table + table->entries[index].offset);
    }
    return ref;
}

void* FUN_001bd534(Unk1BD4CC* self, u32 id) {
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

void* FUN_001bd708(Unk1BD508Ref ref) {
    switch (ref.entry->kind) {
        case 0:
            return NULL;
        case 0x220C:
            return NULL;
        case 0x220D:
            return (u8*)ref.entry + ref.entry->offset;
    }
    return NULL;
}

s32 FUN_001bd734(Unk1BD508Ref ref) {
    switch (ref.entry->kind) {
        case 0:
            return 2;
        case 0x220C:
            return 0;
        case 0x220D:
            return 1;
    }
    return 2;
}

Unk1BD758* FUN_001bd758(Unk1BD508Ref ref) {
    switch (ref.entry->kind) {
        case 0:
            return NULL;
        case 0x220C:
            return (Unk1BD758*)((u8*)ref.entry + ref.entry->offset);
    }
    return NULL;
}

Unk1BD780* FUN_001bd780(Unk198DE0Ref ref) {
    return (Unk1BD780*)((u8*)ref.entry + ref.entry->offset);
}

Unk1BD78C* FUN_001bd78c(Unk198DE0Ref ref) {
    return (Unk1BD78C*)((u8*)ref.entry + ref.entry->offset);
}

void* FUN_0060c718(Unk198DE0Ref ref) {
    return (u8*)ref.entry + ref.entry->offset;
}

Unk60C724* FUN_0060c724(Unk198DE0Ref ref) {
    return (Unk60C724*)((u8*)ref.entry + ref.entry->offset);
}
}
