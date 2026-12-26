/* RVCT 4.1 b1049 matched TU. */
/* The constructor (0x140448) of the class at vtable 0x63B464 (Unk63B168Lookup in include/sound/archive.h). Slot 0 is
 * not defined here, so this file does not emit the vtable. No assert string names the file. Written from the game's
 * code. */
#include "sound/unk_63b4a8.h"

Unk63B168Lookup::Unk63B168Lookup() {
    source = NULL;
    unk_208 = 0;
    unk_20A = 0;
}

extern "C" void FUN_005d5804(Unk63B168Lookup* self, Unk63B0D4* source) {
    self->source = source;
}
