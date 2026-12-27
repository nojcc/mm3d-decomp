/* armcc 5.04 b82 matched TU. */
/* FUN_0018048c (0x18048C): looks an entry up by index in a table of offsets and returns its id and data pointer. A
 * slot of the class at 0x63B20C calls it. Written from the game's code: no zeldaret counterpart. No assert string names
 * the file, so the name is a placeholder. */
#include "global.h"
#include "sound/archive.h"

struct Unk18048CEntry {
    /* 0x0 */ u32 id;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ s32 dataOffset; // -1: no data
};

extern "C" {

bool FUN_0018048c(Unk18048C* self, Unk18048CResult* result, u32 index) {
    Unk18048CTable* table = self->table;

    if (table != NULL && index < table->count) {
        Unk18048CEntry* entry = (Unk18048CEntry*)((u8*)table + table->entries[index].offset);

        if (entry != NULL) {
            s32 dataOffset;
            u8* data;

            result->id = entry->id;
            dataOffset = entry->dataOffset; // -1 for an entry with no data
            data = self->data;
            result->data = dataOffset == -1 ? NULL : data + dataOffset;
            return true;
        }
    }
    return false;
}
}
