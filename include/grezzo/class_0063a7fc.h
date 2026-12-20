// The Items screens' base (vtable address point 0x63A7FC, header at 0x63A7F4) as a class deriving from Unk63A0DC. Its
// other slots are written as C functions on ItemScreen (include/z3Dui.h); slot 8 calls the base's Update, a member,
// so it is written here. No assert string names it.
#ifndef MM3D_CLASS_0063A7FC_H
#define MM3D_CLASS_0063A7FC_H

#include "grezzo/class_0063a0dc.h"

struct Unk63A7FC : Unk63A0DC {
    virtual ~Unk63A7FC();                  // [0] 0x5C2A40
    void Update(UiScreenContext* context); // [8] 0x5A1BC8: the base's (a tail call armlink made a NOP)
};

#endif
