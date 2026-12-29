// A heap with a critical section after it: the one at 0x6A3F20 behind operator new and delete, and the movie player's.
// Each call takes the lock for its length. No assert string names the class. Written from the game's code.
#ifndef MM3D_GREZZO_LOCKED_HEAP_H
#define MM3D_GREZZO_LOCKED_HEAP_H

#include "global.h"
#include "grezzo/os_scoped_lock.h"

extern "C" {
void* FUN_0013cb60(struct Unk63AF88* heap, u32 size, s32 align, s32 arg3, s32 arg4, s32 arg5); // 0x13CB60: allocates
}

struct LockedHeap : Unk63AF88 {
    void* Alloc(u32 size, s32 align, s32 arg3 = 0, s32 arg4 = 0, s32 arg5 = 0) {
        OsScopedLock scopedLock(&lock);

        return FUN_0013cb60(this, size, align, arg3, arg4, arg5);
    }
    void Free(void* ptr) {
        OsScopedLock scopedLock(&lock);

        FUN_00151ce4(this, ptr);
    }

    /* 0x58 */ OsCriticalSection lock;
};

extern "C" {
extern LockedHeap* D_006A3F20;

void FUN_0013cb38(struct Unk63AF88* heap, void* start, u32 size, u32 arg3); // 0x13CB38: makes the heap
void* FUN_002ff594(u32 size);                                               // 0x2FF594: allocates a block aligned to 4
void FUN_00300238(void* ptr); // 0x300238: frees a block, or nothing for NULL
}

#endif
