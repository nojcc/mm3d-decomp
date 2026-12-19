// The class whose vtable address point is 0x63B9E8 (header at 0x63B9E0); the code at 0x11576C refers to it. Its three
// slots pass their argument to a virtual slot of each element of one of two arrays. No assert string names it.
#ifndef MM3D_CLASS_0063B9E8_H
#define MM3D_CLASS_0063B9E8_H

#include "global.h"

// The elements, as far as the slots call them.
struct Unk63B9E8Item {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C(void* arg);
    virtual void vfunc_10(void* arg);
    virtual void vfunc_14(void* arg);
};

struct Unk63B9E8 {
    void FUN_005dff9c(void* arg); // [0] 0x5DFF9C: slot 4 of each of unk_10 that is set
    void FUN_005dff04(void* arg); // [1] 0x5DFF04: slot 3 of each of unk_0C
    void FUN_005dff4c(void* arg); // [2] 0x5DFF4C: slot 5 of each of unk_10 that is set

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x2];
    /* 0x06 */ u16 unk_10Count;
    /* 0x08 */ u16 unk_0CCount;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ Unk63B9E8Item** unk_0C;
    /* 0x10 */ Unk63B9E8Item** unk_10;
};

#endif
