/* armcc 5.04 b82 matched TU. */
/* Slot 3 of the vtable at 0x63A1E4 (header at 0x63A1DC), a class that keeps an object's archive (ZARInfo) at +0x04,
 * as SkelAnime does. No assert string names the class or the file, so the names are placeholders. No zeldaret
 * counterpart. The game places it among the leaf functions armlink moved to the end of .text. */
#include "global.h"

extern "C" {

// The archive's filetypeMap[1] file at index, or NULL without an archive.
void* FUN_0060a678(SkelAnime* self, s32 index) {
    if (self->zarInfo != NULL) {
        return FUN_0022dd3c(self->zarInfo, index);
    }
    return NULL;
}
}
