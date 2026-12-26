// The class whose vtable address point is 0x63B6C0 (header at 0x63B6B8), a pool of the objects whose vtable is at
// 0x63B5E0: slot 0 builds one in a block from its free list, slot 1 destroys one and gives its block back, slot 2
// counts the free blocks. No assert string names it.
#ifndef MM3D_CLASS_0063B6C0_H
#define MM3D_CLASS_0063B6C0_H

#include "sound/track.h"

struct Unk63B5E0;

extern "C" {
// Reads a command stream from obj's +0x1C; unread (1404 bytes).
s32 FUN_0060e224(s32 arg0, Unk63B5E0* obj, s32 arg2); // 0x60E224
}

// The pooled object (vtable 0x63B5E0), derived from Unk63B520: its constructor (0x5D8DA4) calls that class's
// (0x5D811C) first. Its destructor only calls that class's, a tail call armlink's --branchnop made a NOP, as that
// destructor follows it. Slot 2 (0x60E210) passes unk_134, itself and its argument to FUN_0060e224, likewise.
struct Unk63B5E0 : Unk63B520 {
    virtual ~Unk63B5E0();          // [0] 0x5D81BC, [1] 0
    virtual s32 vfunc_08(s32 arg); // [2] 0x60E210

    /* 0x134 */ s32 unk_134;
};

// A singly linked free list of blocks, each block's first word the next one.
struct Unk63B6C0FreeList {
    void* Pop();            // 0x1D0FAC: the first block, unlinked (NULL when empty)
    void Push(void* block); // 0x1CCDA4: links the block in first
    s32 GetCount() const;   // 0x60EC74: how many blocks it has

    void Free(Unk63B5E0* obj) {
        if (obj != NULL) {
            obj->~Unk63B5E0();
            Push(obj);
        }
    }

    /* 0x00 */ void* head;
};

struct Unk63B6C0 {
    Unk63B5E0* Create(Unk1B5E04* voice); // [0] 0x5DA574
    void Destroy(Unk63B5E0* obj);        // [1] 0x5DA5AC
    s32 GetFreeCount() const;            // [2] 0x60EC6C

    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ Unk63B6C0FreeList freeList;
};

#endif
