// The classes whose vtable address points are 0x63AA90 and 0x63AAA4 (headers at 0x63AA88 and 0x63AA9C): two slots
// each, the first calling the object at 0x0C (slot 3 with 3, 0 and slot 5 with 4, 0), the second resetting fields
// (0x12CAB0, 0x15117C). No assert string names them.
#ifndef MM3D_CLASS_0063AA90_H
#define MM3D_CLASS_0063AA90_H

#include "global.h"

struct Unk63AA90Target {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C(s32 arg0, s32 arg1);
    virtual void vfunc_10();
    virtual void vfunc_14(s32 arg0, s32 arg1);
};

struct Unk63AA90 {
    void vfunc_00(); // [0] 0x5C4D14: the target's slot 3 with 3, 0

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ Unk63AA90Target* target;
};

struct Unk63AAA4 {
    void vfunc_00(); // [0] 0x5C4D2C: the target's slot 5 with 4, 0

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ Unk63AA90Target* target;
};

#endif
