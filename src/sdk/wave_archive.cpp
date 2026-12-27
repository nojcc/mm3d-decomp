/* RVCT 4.1 b1049. FUN_00199148 is NON_MATCHING: see the comment on it. */
/* FUN_00199148 (0x199148): a wave of the archive by its index, from the table of pointers when there is one, else from
 * its offset in the file's data block; NULL out of range. Matches only on RVCT 4.1. No assert string names the file, so
 * the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/wave_archive.h"

extern "C" {

#ifdef NON_MATCHING
// About 21 words off. It matches with the entry read through a getter that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void* FUN_00199148(Unk199148* self, u32 index) {
    if (!self->isValid || index >= self->table->count) {
        return NULL;
    }
    if (self->waves != NULL) {
        return self->waves[index];
    }
    return &((Unk199148Data*)FUN_00198dac(self->file))->bytes[self->table->entries[index].offset];
}
#endif
}
