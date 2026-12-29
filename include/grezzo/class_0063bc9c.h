// The class whose vtable address point is 0x63BC9C (header at 0x63BC94). No assert string names it. It derives from
// the class at 0x63C030: slots 2 to 10 are that class's, and slot 12 calls that class's slot 12. Slots 11 and 13 are
// its own overrides; slot 14 (0x5E856C) is its own.
#ifndef MM3D_CLASS_0063BC9C_H
#define MM3D_CLASS_0063BC9C_H

#include "grezzo/class_0063c030.h"

struct Unk63BC9C : Unk63C030 {
    virtual ~Unk63BC9C();                                       // [0] 0x5E8FA4, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_2C(MtxF* arg1, MtxF* arg2, Vec3f* arg3); // [11] 0x5E8B7C
    virtual void vfunc_30();                                    // [12] 0x5E8B64
    virtual void vfunc_34();                                    // [13] 0x5E8758
    virtual void vfunc_38();                                    // [14] 0x5E856C
};

#endif
