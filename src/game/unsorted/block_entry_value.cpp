/* armcc 5.04 b82 matched TU. */
/* FUN_0015a98c: looks an id up in the archive's information and returns what 0x16A3F8 finds for the entry, or 0 when
 * there is none; called from 0x1C66FC. Written from the game's code; no assert string names the file. 0x1806E0,
 * inside the row at 0x1806D8, has the same shape with another callee in place of 0x16A3F8. */
#include "sdk/sound_archive.h"

extern "C" {
s32 FUN_0015a98c(Unk1BD798* self, u32 id) {
    Unk198DE0Ref ref = FUN_00198de0(self->info, id);

    if (ref.entry != NULL) {
        return FUN_0016a3f8(ref.entry);
    }
    return 0;
}
}
