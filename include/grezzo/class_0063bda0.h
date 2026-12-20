// The class whose vtable address point is 0x63BDA0 (header at 0x63BD98). Its destructor (0x5EB598) ends in the one at
// 0x1421B8, so it derives from the class at 0x63C094, as Model does; that base is not declared yet, and slots 3, 4, 6,
// 9 and 10 are the base's. No assert string names it.
#ifndef MM3D_CLASS_0063BDA0_H
#define MM3D_CLASS_0063BDA0_H

#include "grezzo/class_0063c030.h"

struct Unk63BDA0 {
    virtual ~Unk63BDA0();                             // [0] 0x5EB598, [1] 0
    virtual void vfunc_08(Unk63C030Visitor* visitor); // [2] 0x5EB46C: calls the visitor's slot 8 with itself
};

#endif
