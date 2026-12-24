// The class whose vtable address point is 0x63C3BC (header at 0x63C3B4). No assert string names
// it. It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894).
#ifndef MM3D_CLASS_0063C3BC_H
#define MM3D_CLASS_0063C3BC_H

#include "grezzo/class_0063c814.h"

struct Unk63C3BC : Unk63C814 {
    Unk63C3BC();                               // 0x5F6B98
    virtual ~Unk63C3BC();                      // [0] 0x5F6BD0, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);            // [2] 0x5F5880
    virtual void vfunc_0C();                   // [3] 0x5F6B94
    virtual void vfunc_1C();                   // [7] 0x5F6460
    virtual void vfunc_20();                   // [8] 0x5F5AE8
    virtual void vfunc_28(s32 index, s32 arg); // [10] 0x5F598C

    /* 0x170 */ void* slots[4];
    /* 0x180 */ char unk_180[0xB8];
    /* 0x238 */ void* layout;
    /* 0x23C */ void* widget;
    /* 0x240 */ char unk_240[0x20];
    /* 0x260 */ u8 unk_260;
};

#endif
