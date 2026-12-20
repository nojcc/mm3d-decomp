// The class whose vtable address point is 0x63A7F0 (header at 0x63A7E8), a vtable of one slot. No assert string names
// it. As Unk63A9EC's slot 2, its slot 0 reacts to an event of the object it holds, which has a layout at 0x15C.
#ifndef MM3D_CLASS_0063A7F0_H
#define MM3D_CLASS_0063A7F0_H

#include "grezzo/class_0063a9ec.h" // Unk63A9ECOwner, D_0011DBEC

struct Unk63A7F0 {
    void vfunc_00(s32 event); // [0] 0x5BFC6C: on event 1 plays the layout's "close" on its "main" player

    /* 0x00 */ void* vtable;
    /* 0x04 */ Unk63A9ECOwner* owner;
};

#endif
