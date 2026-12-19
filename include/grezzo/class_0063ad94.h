// The class whose vtable address point is 0x63AD94 (header at 0x63AD8C), a stream over a range: slot 6 (0x5C6138)
// seeks from the start, the position or the end, slot 0 reads through the owner's file for its priority, and slot 3
// gives the range's size. The code at 0x5C662C builds it.
// No assert string names it.
#ifndef MM3D_CLASS_0063AD94_H
#define MM3D_CLASS_0063AD94_H

#include "global.h"

// The files the owner keeps, one per priority band; slot 0 reads.
struct Unk63AD94File {
    virtual s32 Read(s32* readSize, s64 offset, void* buffer, u32 size) = 0;
};

// The band of a priority: 2 for 0, 1 for -8 to -1, 0 below, 3 for 1 to 8, 4 above.
static inline s32 Unk63AD94_PriorityIndex(s32 priority) {
    if (priority < 0) {
        return (priority >= -8) ? 1 : 0;
    } else if (priority > 0) {
        return (priority <= 8) ? 3 : 4;
    } else {
        return 2;
    }
}

struct Unk63AD94Owner {
    Unk63AD94File* GetFile(s32 priority) {
        return files[Unk63AD94_PriorityIndex(priority)];
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ Unk63AD94File* files[5];
};

struct Unk63AD94 {
    s32 Read(s32* readSize, s64 offset, void* buffer,
             u32 size);     // [0] 0x5C62B0: clamped to the range, through the band's file
    s32 GetSize(s64* size); // [3] 0x60AF1C: end less start; returns 0

    /* 0x00 */ void* vtable;
    /* 0x04 */ Unk63AD94Owner* owner;
    /* 0x08 */ s64 start;
    /* 0x10 */ s64 end;
    /* 0x18 */ s32 priority;
};

#endif
