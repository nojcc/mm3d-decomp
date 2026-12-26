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
    virtual void vfunc_1C(void* arg);          // [7] 0x5F6460
    virtual void vfunc_20();                   // [8] 0x5F5AE8
    virtual void vfunc_28(s32 index, s32 arg); // [10] 0x5F598C

    /* 0x170 */ void* slots[4];
    /* 0x180 */ char unk_180[0x4C];
    /* 0x1CC */ struct Unk5F6B48* unk_1CC; // FUN_005f6b48 reads its byte at +8
    /* 0x1D0 */ char unk_1D0[0x60];
    /* 0x230 */ UiWidget* unk_230;
    /* 0x234 */ char unk_234[0x4];
    /* 0x238 */ void* layout;
    /* 0x23C */ void* widget;
    /* 0x240 */ char unk_240[0x8];
    /* 0x248 */ UiWidget* unk_248;
    /* 0x24C */ char unk_24C[0x14];
    /* 0x260 */ u8 unk_260;
};

#endif
