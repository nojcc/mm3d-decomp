/* armcc 5.04 b82 matched TU. */
/* FUN_00132b34 (0x132B34): stores the size at +0x10, copies its source to the buffer at +4 and, when the byte at +0x18
 * is set, to the buffer at +8 too. Written from the game's code. */
#include "grezzo/class_0063bc4c.h"

extern "C" {

void FUN_00132b34(Unk132B34* self, const void* src, u32 size) {
    self->size = size;
    memcpy(self->unk_04, src, size);
    if (self->unk_18) {
        memcpy(self->unk_08, src, self->size);
    }
}
}
