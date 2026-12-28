// The class whose vtable address point is 0x63C0C8 (header at 0x63C0C0): a list of up to 256 objects. The singleton at
// 0x727598 (include/grezzo/class_00639da0.h) keeps four of them. FUN_001332cc (0x1332CC) constructs one. The destructor
// is the key function and is not defined yet, so the vtable is not emitted. No assert string names it.
#ifndef MM3D_CLASS_0063C0C8_H
#define MM3D_CLASS_0063C0C8_H

#include "global.h"

struct Unk63C0C8List {
    /* 0x000 */ s32 count;
    /* 0x004 */ void* items[256];
};

struct Unk63C0C8 {
    Unk63C0C8();                                     // 0x1332CC
    virtual ~Unk63C0C8();                            // [0] 0x1332E0: empties it; [1] 0
    virtual void vfunc_08(void* visitor, s32 order); // [2] 0x5EF054: passes it to each item, last first if order is 1
    virtual void vfunc_0C(void* compare);            // [3] 0x5EEFC8: sorts the items by slot 0 of its argument

    /* 0x004 */ Unk63C0C8List list;
}; // size = 0x408

extern "C" {
void FUN_001332b4(Unk63C0C8* self);             // 0x1332B4: empties the list
void FUN_001332c0(Unk63C0C8* self);             // 0x1332C0: empties the list
void FUN_00224104(Unk63C0C8* self, void* item); // 0x224104: appends item to the list
}

#endif
