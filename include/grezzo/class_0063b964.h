// The class whose vtable address point is 0x63B964 (header at 0x63B95C): a factory, as Unk63B8FC. Slot 0 (0x5DF454)
// returns 28, the size of what it makes, and slot 2 (0x5DF45C) constructs a Unk63B890 in the memory it is given. No
// assert string names it.
#ifndef MM3D_CLASS_0063B964_H
#define MM3D_CLASS_0063B964_H

#include "global.h"

// The class whose vtable address point is 0x63B890 (header at 0x63B888), 28 bytes. Its constructor reads its fields
// from the data arg1 points to (offsets at +8 on, each from arg1), scaling a Vec3f by a constant, and passes arg4 to
// 0x5DFC54; it does not read arg2 or arg3.
struct Unk63B890 {
    Unk63B890(void* arg1, s32 arg2, s32 arg3, void* arg4, s32 arg5); // 0x5DE96C
    virtual ~Unk63B890();

    /* 0x04 */ char unk_04[0x18];
}; // size = 0x1C

struct Unk63B964 {
    virtual u32 vfunc_00();                                                                  // [0] 0x5DF454: 28
    virtual void vfunc_04();                                                                 // [1] 0
    virtual void* vfunc_08(void* mem, void* arg1, s32 arg2, s32 arg3, void* arg4, s32 arg5); // [2] 0x5DF45C
};

#endif
