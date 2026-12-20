// The class whose vtable address point is 0x63CB94 (header at 0x63CB8C), 29 slots, none of them a destructor: slot 0
// (0x6017AC) walks a list, and most of the others advance unk_0C by unk_08 and a fixed step. No assert string names
// it.
#ifndef MM3D_CLASS_0063CB94_H
#define MM3D_CLASS_0063CB94_H

#include "global.h"

struct Unk63CB94 {
    virtual void vfunc_00(void* arg); // [0] 0x6017AC
    virtual void vfunc_04();          // [1] 0x601784
    virtual void vfunc_08();          // [2] 0x601798
    virtual void vfunc_0C(s32 arg);   // [3] 0x601878
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2C();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3C();
    virtual void vfunc_40();
    virtual void vfunc_44(); // [17] 0x601830
    virtual void vfunc_48(); // [18] 0x601848
    virtual void vfunc_4C(); // [19] 0x601860
    virtual void vfunc_50(); // [20] 0x60189C
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual void vfunc_5C();
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual void vfunc_68(); // [26] 0x60181C
    virtual void vfunc_6C();
    virtual void vfunc_70();

    /* 0x04 */ void* unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
};

#endif
