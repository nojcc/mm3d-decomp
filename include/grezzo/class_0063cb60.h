// The class whose vtable address point is 0x63CB60 (header at 0x63CB58), a factory with the shape of Unk63CC14: slot 0
// (0x6122A8) gives an object's size by its index (0x170 for none), slot 1 (0x601220) constructs, and slot 2 (0x6012BC)
// destroys through the object's virtual destructor. No assert string names it.
#ifndef MM3D_CLASS_0063CB60_H
#define MM3D_CLASS_0063CB60_H

#include "global.h"

// What Unk63CB60 makes, as far as its slot 2 uses it.
struct Unk63CB60Obj {
    virtual ~Unk63CB60Obj();
};

struct Unk63CB60 {
    virtual u32 vfunc_00(s32 index);          // [0] 0x6122A8
    virtual void vfunc_04();                  // [1] 0x601220
    virtual void vfunc_08(Unk63CB60Obj* obj); // [2] 0x6012BC: obj's virtual destructor
};

#endif
