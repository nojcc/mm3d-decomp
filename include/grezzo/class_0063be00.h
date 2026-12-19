// The class whose vtable address point is 0x63BE00 (header at 0x63BDF8). No assert string names it. It derives from
// Unk63BBB4: its destructor (0x5E5268) falls into that one's, and slots 3 to 16 are that class's.
#ifndef MM3D_CLASS_0063BE00_H
#define MM3D_CLASS_0063BE00_H

#include "grezzo/class_0063bbb4.h"

struct Unk63BE00 : Unk63BBB4 {
    virtual ~Unk63BE00();                         // [0] 0x5E5268, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_50();                      // [20] 0x5EBE74
    virtual void vfunc_64(Unk63BBB4Shape* shape); // [25] 0x5EBE04: the same code as Unk63BBB4's

    /* 0x144 */ char unk_144[0x1C];
    /* 0x160 */ u8 unk_160; // vfunc_50 sets it
    /* 0x161 */ char unk_161[0x2B];
    /* 0x18C */ u8 unk_18C; // vfunc_50 clears it
};

#endif
