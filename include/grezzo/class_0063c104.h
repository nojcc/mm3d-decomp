// The class whose vtable address point is 0x63C104 (header at 0x63C0FC). No assert string names it.
// Its vtable has only the two destructor slots.
#ifndef MM3D_CLASS_0063C104_H
#define MM3D_CLASS_0063C104_H

#include "global.h"

struct Unk63C104 {
    virtual ~Unk63C104(); // [0] 0x5EF754, [1] 0 (--vfe removed the deleting one)

    /* 0x04 */ void* unk_04[3];
};

extern "C" {
void FUN_001de154(void* p); // 0x1DE154
}

#endif
