// The class whose vtable address point is 0x63B9FC (header at 0x63B9F4), deriving from Unk63B768Base
// (include/grezzo/class_0063b768.h); the code at 0x5E1504 builds it. Slots 9 and 11 set two positions. No assert
// string names it.
#ifndef MM3D_CLASS_0063B9FC_H
#define MM3D_CLASS_0063B9FC_H

#include "grezzo/class_0063b768.h"

struct Unk63B9FC : Unk63B768Base {
    void FUN_005e0d54(Vec3f* pos); // [9] 0x5E0D54
    void FUN_005e0d38(Vec3f* pos); // [11] 0x5E0D38

    /* 0x2C */ char unk_2C[0x30];
    /* 0x5C */ Vec3f unk_5C;
    /* 0x68 */ char unk_68[0xC];
    /* 0x74 */ Vec3f unk_74;
};

#endif
