// The class whose vtable address point is 0x63BFE4 (header at 0x63BFDC). Its destructor (0x1331E8) ends in the one at
// 0x1421B8, so it derives from the class at 0x63C094, as Model and Unk63C030 do; that base is not declared yet. Slots
// 4, 6, 9 and 10 are the base's. No assert string names it.
#ifndef MM3D_CLASS_0063BFE4_H
#define MM3D_CLASS_0063BFE4_H

#include "grezzo/class_0063c030.h"

struct Unk63BFE4 {
    virtual ~Unk63BFE4();                             // [0] 0x1331E8, [1] 0
    virtual void vfunc_08(Unk63C030Visitor* visitor); // [2] 0x5EDAD4: calls the visitor's slot 5 with itself
};

#endif
