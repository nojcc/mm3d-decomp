/* armcc 5.04 b82 matched TU. */
/* FUN_0015cc28 (0x15CC28): takes the oldest entry of a message queue under its lock, and wakes a thread that waits for
 * room; returns false when the queue is empty. No assert string names the file, so the name is a placeholder. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

typedef struct Unk15CC28 {
    /* 0x00 */ s32* entries;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ char unk_0C[0x8]; // the threads that wait for room
    /* 0x14 */ OsCriticalSection lock;
    /* 0x20 */ u32 capacity;
    /* 0x24 */ u32 first;
    /* 0x28 */ s32 count;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 roomWaiters;
} Unk15CC28;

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
