// The class whose vtable address point is 0x63CC7C (header at 0x63CC74). No assert string names it.
// It derives from the class at 0x63C814 and keeps that one's slots 2 and 3.
#ifndef MM3D_CLASS_0063CC7C_H
#define MM3D_CLASS_0063CC7C_H

#include "grezzo/class_0063c814.h"

struct Unk63CC7C : Unk63C814 {
    virtual ~Unk63CC7C(); // [0] 0x6023C4, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_10(void* a, void* b, void* c, f32 speed, s32 extra); // [4] 0x602174
    virtual void vfunc_1C(void* arg);                                       // [7] 0x60210C

    /* 0x170 */ UiAnimPlayer* player;
    /* 0x174 */ char unk_174[0xC];
    /* 0x180 */ void* unk_180;
};

#endif
