// The class whose vtable address point is 0x63A90C (header at 0x63A904). No assert string names it. It holds the play
// state; its slots 2 and 3 are byte-identical (both set play->unk_CCC0 and clear unk_CCC1).
#ifndef MM3D_CLASS_0063A90C_H
#define MM3D_CLASS_0063A90C_H

#include "global.h"

struct Unk63A90C {
    virtual ~Unk63A90C();    // [0] 0x5C2B88; [1] (deleting) is 0
    virtual void vfunc_08(); // [2] 0x5C2B40
    virtual void vfunc_0C(); // [3] 0x5C2B64

    /* 0x04 */ PlayState* play;
};

#endif
