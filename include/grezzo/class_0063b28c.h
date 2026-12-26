// The class whose vtable address point is 0x63B28C (header at 0x63B284): slots 0, 1, 3 and 4 are 0. Slot 2 (0x5D4514)
// hands out memory from a block by bumping a pointer, 32-aligned; slot 5 is 0x60BB5C. No assert string names it.
#ifndef MM3D_CLASS_0063B28C_H
#define MM3D_CLASS_0063B28C_H

#include "global.h"

struct Unk63B28C {
    Unk63B28C();                   // 0x194028
    virtual void vfunc_00();       // [0] 0
    virtual void vfunc_04();       // [1] 0
    virtual void* Alloc(u32 size); // [2] 0x5D4514: NULL when the block is used up
    virtual void vfunc_0C();       // [3] 0
    virtual void vfunc_10();       // [4] 0
    virtual void* vfunc_14();      // [5] 0x60BB5C

    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 end;
    /* 0x14 */ u32 cur;
    /* 0x18 */ u8 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
}; // size = 0x24

#endif
