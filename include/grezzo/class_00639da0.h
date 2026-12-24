// The class whose vtable address point is 0x639DA0 (header at 0x639D98): slot 0 (0x593010) passes a visitor (vtable
// 0x61FD2C) to an object and adds the object to the first list the pointer at +4 holds, and to the second when the
// count at +0xC is above 1; slot 3 is 0x59300C. Slot 0 is declared non-virtual so that this file does not emit the
// vtable. No assert string names it.
#ifndef MM3D_CLASS_00639DA0_H
#define MM3D_CLASS_00639DA0_H

#include "global.h"

extern "C" {
void* FUN_001dd0c4(void);                 // 0x1DD0C4: the word at +0x18 of D_00656B44, or a default when it is 0
void FUN_00224104(void* list, void* obj); // 0x224104: appends obj to the list (its count at +4, entries from +8)
}

// The visitor slot 0 builds on the stack (vtable 0x61FD2C, header at 0x61FD24; slots 2 to 5 and 8 are set, the rest 0).
// No assert string names it.
struct Unk61FD2C {
    Unk61FD2C(void* arg) : unk_04(arg) {
    }
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0x618604

    /* 0x04 */ void* unk_04; // FUN_001dd0c4's
};

// What slot 0 is given: its slot 2 takes the visitor.
struct Unk639DA0Obj {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(Unk61FD2C* visitor);
};

// The two lists the pointer at +4 holds, 0x810 bytes each.
struct Unk639DA0Lists {
    /* 0x000 */ char list0[0x810];
    /* 0x810 */ char list1[0x810];
};

struct Unk639DA0 {
    Unk639DA0();                      // 0x11F04C
    ~Unk639DA0();                     // 0x11F12C
    void vfunc_00(Unk639DA0Obj* obj); // [0] 0x593010

    /* 0x00 */ void* vtable;
    /* 0x04 */ Unk639DA0Lists* lists;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 count;
};

#endif
