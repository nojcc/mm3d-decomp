// The class whose vtable address point is 0x63D224 (header at 0x63D21C): slot 0 (0x612D4C) gives the count at +0x2C,
// slot 1 (0x612D54) an entry of the list at +0x28, and slot 2 is its destructor (0x1353B8), which also sets a second
// vtable pointer at +4 (0x63D33C), so it has a second base not declared here. No assert string names it.
#ifndef MM3D_CLASS_0063D224_H
#define MM3D_CLASS_0063D224_H

#include "global.h"

struct Unk63D224 {
    virtual s32 vfunc_00();            // [0] 0x612D4C: count
    virtual void* vfunc_04(s32 index); // [1] 0x612D54: list[index]
    virtual ~Unk63D224();              // [2] 0x1353B8, [3] 0
    virtual void vfunc_10(s32 arg);    // [4] 0x6089E8: sets unk_30, and unk_40 to 11
    virtual void vfunc_14(s32 arg);    // [5] 0x6089C8: sets unk_44 if arg is, and clears unk_30

    /* 0x04 */ char unk_04[0x24]; // the second base's vtable pointer is at +4
    /* 0x28 */ void** list;
    /* 0x2C */ s32 count;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ char unk_34[0xC];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s8 unk_44;
};

#endif
