// The class whose vtable address point is 0x63A230 (header at 0x63A228). No assert string names it. FUN_00161234
// (0x161234) holds the one instance, 0x6B7B74, built on first use: its constructor only sets the vtable. Its
// destructor (0x12070C) resets the vtable, passes unk_04 and unk_08 to FUN_001dace8 and clears them.
#ifndef MM3D_CLASS_0063A230_H
#define MM3D_CLASS_0063A230_H

#include "global.h"

struct Unk63A230 {
    virtual ~Unk63A230();    // [0] 0x12070C; [1] (deleting) is 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0
    virtual void vfunc_10(); // [4] 0x5A517C
    virtual void vfunc_14(); // [5] 0
    virtual void vfunc_18(); // [6] 0x60A68C
    virtual void vfunc_1C(); // [7] 0x592E0C

    // The body of FUN_00191824, inline in FUN_00191858.
    void FreeBuffers() {
        FUN_001dace8(D_0072F7F0, unk_04);
        FUN_001dace8(D_0072F7F0, unk_08);
        unk_04 = NULL;
        unk_08 = NULL;
    }

    /* 0x04 */ void* unk_04;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ char unk_0C[0x10];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
}; // size = 0x20 (at least)

#endif
