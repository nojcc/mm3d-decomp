// The class whose vtable address point is 0x63CCDC (header at 0x63CCD4), a factory with the shape of Unk63CC14: slot 0
// (0x61231C) looks a word up in the table at 0x61EF4C by its argument, slot 1 (0x602530) constructs, and slot 2
// (0x6025A4) destroys through the object's virtual destructor. No assert string names it.
#ifndef MM3D_CLASS_0063CCDC_H
#define MM3D_CLASS_0063CCDC_H

#include "global.h"

// What Unk63CCDC makes, as far as its slot 2 uses it.
struct Unk63CCDCObj {
    virtual ~Unk63CCDCObj();
};

struct Unk63CCDC {
    virtual u32 vfunc_00(s32 type);           // [0] 0x61231C
    virtual void vfunc_04();                  // [1] 0x602530
    virtual void vfunc_08(Unk63CCDCObj* obj); // [2] 0x6025A4: obj's virtual destructor
};

#endif
