// The class whose vtable address point is 0x639DA0 (header at 0x639D98): slot 0 (0x593010) passes a visitor (vtable
// 0x61FD2C) to an object and adds the object to the first list the pointer at +4 holds, and to the third when the
// count at +0xC is above 1; slot 3 is 0x59300C. Slot 0 is declared non-virtual so that this file does not emit the
// vtable. No assert string names it.
#ifndef MM3D_CLASS_00639DA0_H
#define MM3D_CLASS_00639DA0_H

#include "global.h"
#include "grezzo/class_0063c0c8.h"

extern "C" {
void* FUN_001dd0c4(void); // 0x1DD0C4: the word at +0x18 of D_00656B44, or a default when it is 0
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

// Has an object take the visitor. Always inlined, so the game has no copy of it. The visitor's scope ends before what
// follows, which the game's tail calls show: 0x593010, 0x592FBC and 0x11F000 all need it.
static inline void Accept(Unk639DA0Obj* obj) {
    Unk61FD2C visitor(FUN_001dd0c4());

    obj->vfunc_08(&visitor);
}

struct Unk639DA0 {
    Unk639DA0();                      // 0x11F04C
    ~Unk639DA0();                     // 0x11F12C
    void vfunc_00(Unk639DA0Obj* obj); // [0] 0x593010
    void FUN_0011118c();              // 0x11118C

    /* 0x00 */ void* vtable;
    /* 0x04 */ Unk63C0C8* lists;  // three
    /* 0x08 */ Unk63C0C8* unk_08; // one more
    /* 0x0C */ s32 count;
};

#endif
