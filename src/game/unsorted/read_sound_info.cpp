/* armcc 5.04 b82 matched TU. */
/* FUN_0016aaf0 (0x16AAF0): reads the sound's information into this record. Written from the game's code. */
#include "sdk/sound_archive.h"

extern "C" {

bool FUN_0016aaf0(Unk1BD798* self, u32 id, Unk180248Out* out) {
    Unk198DE0Ref ref = FUN_00198de0(self->info, id);
    Unk198DE0* entry = ref.entry;

    if (entry == NULL) {
        return false;
    }
    out->fileId = entry->unk_00;
    out->unk_04 = entry->unk_04;
    out->unk_10 = entry->unk_08;
    out->unk_14 = FUN_00180520(entry);
    out->unk_15 = FUN_00180544(entry);
    out->unk_0C = FUN_001805c0(entry);
    out->unk_08 = FUN_00180594(entry);
    out->unk_16 = FUN_00180570(entry);
    return true;
}
}
