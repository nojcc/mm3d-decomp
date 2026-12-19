// The class whose vtable holds 0x5EB484 at 0x63BDD8 (in the group vtscan.py starts at 0x63BDAC, beside entries of the
// 0x63C030 family). No assert string names it, and its address point is not settled.
#ifndef MM3D_CLASS_0063BDAC_H
#define MM3D_CLASS_0063BDAC_H

#include "global.h"

struct Unk63BDAC {
    virtual void vfunc_00() = 0;
    virtual void vfunc_04() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_0C() = 0;

    void FUN_005eb484(); // 0x5EB484: calls vfunc_0C
};

#endif
