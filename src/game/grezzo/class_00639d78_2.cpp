/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00592e14 (0x592E14): allocates the data of a request that owns it, from the block of its key if it has one
 * (fileEntity.cpp(126)). Written from the game's code. */
#include "grezzo/class_00639d78.h"
#include "source_locations.h"
#include <stdlib.h>

extern "C" {

#ifdef NON_MATCHING
// About 16 words off: the game shares the branch that stops on a failed allocation.
void FUN_00592e14(Unk639D78* self) {
    if ((self->flags & 1) && self->data == NULL) {
        u32 key = self->unk_0C;

        if (key != 0) {
            self->data = FUN_0060a020(self->mgr->heap, key);
            if (self->data != NULL) {
                abort();
            }
            self->data = FUN_0060a0a8(self->mgr->heap, key, self->size);
            if ((self->flags & 2) && self->data == NULL) {
                abort();
            }
        } else {
            self->data = FUN_001df978(self->mgr->heap, self->size, LOC_fileEntity_cpp_126);
            if ((self->flags & 2) && self->data == NULL) {
                abort();
            }
        }

        if (self->data != NULL) {
            FUN_00192c18(self->mgr->heap, self->data, self->path);
        }
    }
}
#endif
}
