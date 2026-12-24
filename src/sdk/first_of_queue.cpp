/* RVCT 4.1 b1049 matched TU. */
/* FUN_0019410c (0x19410C): the first entry of one of three queues, or NULL when it is empty; it also takes the entry
 * off the queue when remove is set. FUN_00140600 (0x140600): calls FUN_001561f0 on the part at +0x10 of its object
 * under the lock. No assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

typedef struct Unk19410CQueue {
    /* 0x0 */ void* head;
    /* 0x4 */ u8* first; // the link at +4 of an entry
    /* 0x8 */ u32 unk_8;
} Unk19410CQueue;

typedef struct Unk19410C {
    /* 0x00 */ Unk19410CQueue queues[3];
    /* 0x24 */ char unk_24[0x8];
    /* 0x2C */ OsCriticalSection lock;
} Unk19410C;

typedef struct Unk140600 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ OsCriticalSection lock;
    /* 0x10 */ char unk_10[0x4];
} Unk140600;

extern "C" {

s32 FUN_001561f0(void* self, s32 arg1, s32 arg2); // 0x1561F0

s32 FUN_00140600(Unk140600* self, s32 arg1, s32 arg2) {
    OsCriticalSection* lock = &self->lock;
    s32 result;

    FUN_00192be0(lock);
    result = FUN_001561f0(self->unk_10, arg1, arg2);
    FUN_00192c40(lock);
    return result;
}

void* FUN_0019410c(Unk19410C* self, s32 i, s32 remove) {
    OsCriticalSection* lock = &self->lock;

    FUN_00192be0(lock);
    if (self->queues[i].head != NULL) {
        u8* first = self->queues[i].first;
        void* entry = first - 4;

        if (remove) {
            FUN_00154fac(&self->queues[i].head, first);
        }
        FUN_00192c40(lock);
        return entry;
    }
    FUN_00192c40(lock);
    return NULL;
}
}
