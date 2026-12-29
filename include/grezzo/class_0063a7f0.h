// The class whose vtable address point is 0x63A7F0 (header at 0x63A7E8), a vtable of one slot. No assert string names
// it. FUN_0010fe30 constructs one (0x1100BC). As Unk63A9F4's slot 1, its slot 0 reacts to an event of the screen that
// holds it.
#ifndef MM3D_CLASS_0063A7F0_H
#define MM3D_CLASS_0063A7F0_H

#include "grezzo/class_0063a9f4.h" // D_0011DBEC

struct Unk63A7F0 {
    Unk63A7F0(Unk10FE30* owner) : owner(owner) {
    }
    virtual void vfunc_00(s32 event); // [0] 0x5BFC6C: on event 1 plays the layout's "close" on its "main" player

    /* 0x04 */ Unk10FE30* owner;
}; // size = 0x8

#endif
