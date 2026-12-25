/* armcc 5.04 b82 matched TU. */
/* FUN_0015cc28 (0x15CC28): takes the oldest entry of a message queue under its lock, and wakes a thread that waits for
 * room; returns false when the queue is empty. No assert string names the file, so the name is a placeholder. Written
 * from the game's code. */
#include "unk_15cc28.h"

extern "C" {

void FUN_001518c4(void* self, s32 count); // 0x1518C4: wakes threads

bool FUN_0015cc28(Unk15CC28* self, s32* out) {
    OsCriticalSection* lock = &self->lock;

    FUN_00192be0(lock);
    if (self->count > 0) {
        *out = self->entries[self->first];
        self->first = (self->first + 1) % self->capacity;
        self->count--;
        if (self->roomWaiters > 0) {
            FUN_001518c4(self->unk_0C, 1);
        }
        FUN_00192c40(lock);
        return true;
    }
    FUN_00192c40(lock);
    return false;
}
}
