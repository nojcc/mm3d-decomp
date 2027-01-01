/* RVCT 4.1 b1049 matched TU. */
/* Loading what a bank uses. Written from the game's code; no assert string names the file. */
#include "sound/archive.h"

extern "C" {

// FUN_0016a41c (0x16A41C), from the game's code: the bank's file has to be there when flags has 4 or 8, and with 8 each
// wave in the bank's table is loaded.
bool FUN_0016a41c(Unk63B168Lookup* self, u32 id, u32 flags) {
    const void* file = self->Lookup_vfunc_10(FUN_00180700(self->source, id));

    if ((flags & 0xC) && file == NULL) {
        return false;
    }
    if (flags & 8) {
        Unk180420 reader(file);
        const Unk5D5F2CTable* table = (const Unk5D5F2CTable*)FUN_00180420(&reader);

        if (table == NULL) {
            return false;
        }
        for (u32 i = 0; i < table->count; i++) {
            const Unk5D5F2CEntry* entry = table->Get(i);

            if (entry == NULL) {
                return false;
            }
            if (!FUN_0016a880(self, entry->archiveId, entry->waveIndex)) {
                return false;
            }
        }
    }
    return true;
}
}
