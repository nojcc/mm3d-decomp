/* armcc 5.04 b82 matched TU. */
/* Two setters of the draw description (Unk79CEC0Desc), which 0x5E17F8 fills with defaults: FUN_005e1ae4 (0x5E1AE4)
 * sets its first array and the count of its entries, FUN_005e17b8 (0x5E17B8) its indices and their count. Written from
 * the game's code; no assert string names the file. */
#include "unk_79cec0.h"

extern "C" {

void FUN_005e1ae4(Unk79CEC0Desc* self, const void* entries, s32 count) {
    self->entries = entries;
    self->entryCount = count;
}

void FUN_005e17b8(Unk79CEC0Desc* self, const u16* indices, s32 count) {
    self->indices = indices;
    self->indexCount = count;
}
}
