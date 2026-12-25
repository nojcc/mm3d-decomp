/* armcc 5.04 b82 matched TU. */
/* FUN_0016aaf0 (0x16AAF0): reads the sound's information into this record. Written from the game's code. */
#include "sdk/sound_archive.h"

struct Unk16AAF0O {
    u32 a, b, c, d, e;
    u8 f, g, h;
};

extern "C" {

bool FUN_0016aaf0(Unk1BD798* self, u32 id, Unk16AAF0O* out) {
    Unk198DE0Ref ref = FUN_00198de0(self->info, id);
    Unk198DE0* entry = ref.entry;

    if (entry == NULL) {
        return false;
    }
    out->a = entry->unk_00;
    out->b = entry->unk_04;
    out->e = entry->unk_08;
    out->f = FUN_00180520(entry);
    out->g = FUN_00180544(entry);
    out->d = FUN_001805c0(entry);
    out->c = FUN_00180594(entry);
    out->h = FUN_00180570(entry);
    return true;
}
}
