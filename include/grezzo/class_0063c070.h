// The most base class of the one at 0x63C030. Its vtable address point is 0x63C070 (header at
// 0x63C068). The constructor at 0x142060 stores that vtable, then the class at 0x63C094 is built on
// top of it. No assert string names it. The destructor is 0x157CAC, which the function table folds
// into 0x157C94, so it is not defined here and this file does not emit the vtable.
#ifndef MM3D_CLASS_0063C070_H
#define MM3D_CLASS_0063C070_H

#include "global.h"

struct Unk5E2FB8;

struct Unk63C070 {
    virtual ~Unk63C070();          // [0] 0x157CAC, [1] 0
    virtual void vfunc_08();       // [2] 0x5EED38
    virtual void vfunc_0C();       // [3] 0
    virtual void vfunc_10();       // [4] 0
    virtual void vfunc_14();       // [5] 0
    virtual Unk5E2FB8* vfunc_18(); // [6] 0x610AD4: the shared zero position

    Unk63C070();

    /* 0x04 */ void* unk_04;
    /* 0x08 */ void* unk_08;
};

#endif
