// The class whose vtable address point is 0x63CC14 (header at 0x63CC0C), a factory with the shape of Unk63AAE8: slot 0
// (0x6122D0) looks a word up in the table at 0x61D834 by its second argument, slot 1 (0x6018B4) constructs, and slot 2
// (0x601AD8) destroys through the object's virtual destructor. No assert string names it.
#ifndef MM3D_CLASS_0063CC14_H
#define MM3D_CLASS_0063CC14_H

#include "global.h"

// What Unk63CC14 makes, as far as its slot 2 uses it.
struct Unk63CC14Obj {
    virtual ~Unk63CC14Obj();
};

struct Unk63CC14 {
    virtual u32 vfunc_00(s32 arg1, s32 type); // [0] 0x6122D0
    virtual void vfunc_04();                  // [1] 0x6018B4
    virtual void vfunc_08(Unk63CC14Obj* obj); // [2] 0x601AD8: obj's virtual destructor
};

#endif
