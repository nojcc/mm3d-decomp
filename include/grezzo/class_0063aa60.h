// The class whose vtable address point is 0x63AA60 (header at 0x63AA58), a layout builder. It runs twice over the
// layout's data: with unk_4A set it only adds up the sizes of what it would build (unk_40); otherwise it builds each
// object in place in its arena (base 0x30, capacity 0x34, used 0x38) and records it in the layout at 0x24. Slot 1
// (0x5C4978) and the failure path of slot 7 call 0x5C46BC, which stops the build. No assert string names it.
#ifndef MM3D_CLASS_0063AA60_H
#define MM3D_CLASS_0063AA60_H

#include "global.h"

// The 0x140-byte object slot 2 builds (vtable 0x63AC50): a UiWidget at 0x04 (its constructor is 0x5C5770).
struct Unk63AC50 {
    Unk63AC50();                         // 0x5C5F98
    void Init(void* layout, void* data); // 0x5C525C: the widget's
    virtual void vfunc_00();

    /* 0x004 */ char widget[0x13C];
};

// The 0x18-byte object slot 7 builds (vtable 0x63AAC8).
struct Unk63AAC8 {
    Unk63AAC8();           // 0x5C4EBC
    void Init(void* data); // 0x5C4E84
    virtual void vfunc_00();

    /* 0x04 */ char unk_04[0x14];
};

struct Unk63AA60Layout {
    /* 0x000 */ char unk_000[0x144];
    /* 0x144 */ Unk63AC50** unk_144;
    /* 0x148 */ char unk_148[0x4];
    /* 0x14C */ Unk63AAC8** unk_14C;
};

struct Unk63AA60 {
    void vfunc_04(s32 arg);               // [1] 0x5C4978: stops the build with 2 unless stopped or arg is set
    void vfunc_08(s32 index, void* data); // [2] 0x5C4740: a Unk63AC50
    void vfunc_1C(s32 index, void* data); // [7] 0x5C48F0: a Unk63AAC8, or stops the build with 1
    void FUN_005c46bc(s32 reason);        // 0x5C46BC: stops the build
    void FUN_0012c88c();                  // 0x12C88C: clears every field but unk_1C and the arena's vtable

    void* Alloc(u32 size) {
        void* mem = NULL;

        if (capacity - used >= size) {
            u32 offset = used;
            used = offset + size;
            mem = base + offset;
        }
        return mem;
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ Unk63AA60Layout* layout;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char unk_2C[0x4]; // an arena's vtable (0x63AA2C); base, capacity and used are its fields
    /* 0x30 */ u8* base;
    /* 0x34 */ u32 capacity;
    /* 0x38 */ u32 used;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u32 totalSize;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ u8 counting;
    /* 0x4B */ u8 stopped;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
};

#endif
