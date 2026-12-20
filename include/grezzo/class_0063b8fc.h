// The class whose vtable address point is 0x63B8FC (header at 0x63B8F4): a factory, as the animation player factories
// (include/grezzo/anim_player_factories.h). Slot 0 (0x5DEC78) returns 4, the size of what it makes, and slot 2
// (0x5DEC80) constructs a Unk63B830 in the memory it is given. No assert string names it.
#ifndef MM3D_CLASS_0063B8FC_H
#define MM3D_CLASS_0063B8FC_H

#include "global.h"

// The class whose vtable address point is 0x63B830 (header at 0x63B828): only a vtable pointer. Its destructor
// (0x5DE18C) is empty.
struct Unk63B830 {
    virtual ~Unk63B830();    // [0] 0x5DE18C, [1] 0
    virtual void vfunc_08(); // [2] 0x5DDE18
    virtual void vfunc_0C(); // [3] 0x60FB0C
}; // size = 0x4

struct Unk63B8FC {
    virtual u32 vfunc_00();            // [0] 0x5DEC78: 4
    virtual void vfunc_04();           // [1] 0
    virtual void* vfunc_08(void* mem); // [2] 0x5DEC80: a Unk63B830 in mem
};

#endif
