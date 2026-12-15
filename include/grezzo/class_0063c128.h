// The class whose vtable address point is 0x63C128 (header at 0x63C120). No assert string names it.
// Its vtable has only the two destructor slots.
#ifndef MM3D_CLASS_0063C128_H
#define MM3D_CLASS_0063C128_H

#include "global.h"

struct Unk63C128 {
    virtual ~Unk63C128(); // [0] 0x5F0028, [1] 0 (--vfe removed the deleting one)
};

extern "C" {
void FUN_00125d3c(struct Unk63C128* self); // 0x125D3C
}

#endif
