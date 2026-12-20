// The class whose vtable address point is 0x63CE90 (header at 0x63CE88): slot 0 (0x603434) is empty, slots 2 and 3
// (0x60340C, 0x603420) both set the flag at +0x14 of the object at +4, slot 6 is 0x106468 and slot 10 0x6038A8. The
// class at 0x63AA04 has the same shape with the flag at +0x1AD. No assert string names it.
#ifndef MM3D_CLASS_0063CE90_H
#define MM3D_CLASS_0063CE90_H

#include "global.h"

// The object at Unk63CE90's +4, as far as its slots read it.
struct Unk63CE90Target {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u8 unk_14;
};

struct Unk63CE90 {
    virtual ~Unk63CE90();    // [0] 0x603434 (empty), [1] 0
    virtual void vfunc_08(); // [2] 0x60340C: sets target->unk_14
    virtual void vfunc_0C(); // [3] 0x603420: the same

    /* 0x04 */ Unk63CE90Target* target;
};

#endif
