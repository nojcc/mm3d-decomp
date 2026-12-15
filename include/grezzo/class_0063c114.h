// The class whose vtable address point is 0x63C114 (header at 0x63C10C). No assert string names
// it. Slot 0 (0x143760) is already placed. The method at 0x5EFBC0 is slot 2. The destructor is not
// defined here, so this file does not emit the vtable.
#ifndef MM3D_CLASS_0063C114_H
#define MM3D_CLASS_0063C114_H

#include "global.h"

struct Unk63C114;

// The objects in the array at +0x04. 0x5EFBC0 calls the virtual at +0x08.
struct Unk63C114Item {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
};

struct Unk63C114 {
    virtual ~Unk63C114();
    virtual void vfunc_08(); // [2] 0x5EFBC0

    /* 0x04 */ Unk63C114Item* items[8];
};

#endif
