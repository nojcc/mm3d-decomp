// The class whose vtable address point is 0x63A19C (header at 0x63A194; slot 0 is 0). No assert string names it.
// The function at 0x16B670 builds one at +0x14C0 of the 0x14D0-byte object it allocates, with its second argument
// as ops and its third as obj. Most slots pass an object (unk_04) to a function from a table of function pointers
// (ops): an adapter from a C interface to the class's.
#ifndef MM3D_CLASS_0063A19C_H
#define MM3D_CLASS_0063A19C_H

#include "global.h"

typedef struct Unk63A19COps {
    /* 0x00 */ void (*unk_00)(void* obj, s32 arg);
    /* 0x04 */ s32 (*unk_04)(void* obj);
    /* 0x08 */ void (*unk_08)(void* obj, s32 arg);
    /* 0x0C */ void (*unk_0C)(void* obj, s32 arg);
    /* 0x10 */ void* unk_10;
    /* 0x14 */ void (*unk_14)(void* obj);
    /* 0x18 */ void (*unk_18)(void* obj);
    /* 0x1C */ void (*unk_1C)(void* obj);
} Unk63A19COps;

struct Unk63A19C {
    virtual void vfunc_00();                  // [0] 0
    virtual int vfunc_04();                   // [1] 0x60A670: returns 0
    virtual void vfunc_08(s32 arg);           // [2] 0x5A4520: ops->unk_00
    virtual int vfunc_0C();                   // [3] 0x5A4530: returns 1
    virtual void vfunc_10();                  // [4] 0x5A4584: empty
    virtual void vfunc_14(s32 arg, s32* out); // [5] 0x5A4548: ops->unk_04 into out, then ops->unk_08
    virtual void vfunc_18(s32 arg);           // [6] 0x5A4538: ops->unk_0C
    virtual void vfunc_1C();                  // [7] 0
    virtual void vfunc_20();                  // [8] 0x5A4510: ops->unk_18
    virtual void vfunc_24();                  // [9] 0x60A650: ops->unk_14
    virtual void vfunc_28();                  // [10] 0x60A660: ops->unk_1C

    /* 0x04 */ void* obj;
    /* 0x08 */ const Unk63A19COps* ops;
};

#endif
