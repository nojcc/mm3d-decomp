/* armcc 5.04 b82 matched TU. */
/* FUN_001945e4 (0x1945E4): while the byte at +0xC is set and the slot array at +0x8 exists, puts value in slot index
 * (when index is under the count the pointer at +0x4 holds) and returns what was there, else NULL (callers 0x17CA6C,
 * 0x17CCA0, 0x5D1680). Written from the game's code: no zeldaret counterpart. No assert string names the file, so the
 * name is a placeholder. */
#include "global.h"
#include "sdk/wave_archive.h"

extern "C" void* FUN_001945e4(Unk199148* self, u32 index, void* value) {
    if (self->isValid && (self->waves != NULL) && (index < self->table->count)) {
        void* old = self->waves[index];

        self->waves[index] = value;
        return old;
    }
    return NULL;
}
