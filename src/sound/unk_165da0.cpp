/* RVCT 4.1 b1049 matched TU. */
/* Loading what an item of the sound archive uses. Written from the game's code; no assert string names the file. */
#include "sound/archive.h"

extern "C" {

// FUN_00165da0 (0x165DA0), from the game's code: with 1 in kind the item's own file is loaded, and with 4 or 8 each of
// the up to four items it names.
bool FUN_00165da0(Unk63B168Lookup* self, u32 id, struct Unk5D1114Entry* entry, s32 kind, s32 arg4) {
    if ((kind & 1) && FUN_0017cdd8(self, FUN_00180700(self->source, id), entry, arg4, 0) == NULL) {
        return false;
    }
    if (kind & 0xC) {
        Unk19944COut out;

        if (!self->source->FUN_001802fc(id, &out)) {
            return false;
        }
        for (u32 i = 0; i < 4; i++) {
            if (out.unk_04[i] != -1 && !FUN_0016639c(self, out.unk_04[i], entry, kind, arg4)) {
                return false;
            }
        }
    }
    return true;
}
}
