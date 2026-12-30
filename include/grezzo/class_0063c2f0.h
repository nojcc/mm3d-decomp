// The class whose vtable address point is 0x63C2F0 (header at 0x63C2E8). No assert string names
// it. It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894).
#ifndef MM3D_CLASS_0063C2F0_H
#define MM3D_CLASS_0063C2F0_H

#include "grezzo/class_0063c814.h"

struct Unk63C2F0 : Unk63C814 {
    Unk63C2F0();                    // 0x5F5030
    virtual ~Unk63C2F0();           // [0] 0x5F5054, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F3F2C
    virtual void vfunc_0C();        // [3] 0x5F502C
    virtual bool vfunc_14(f32 step, f32 x, f32 y, bool pressed, bool held, bool arg5, UiScreenContext* context,
                          bool arg7);          // [5] 0x5F4020
    virtual void vfunc_1C(void* arg);          // [7] 0x5F44B4
    virtual void vfunc_20();                   // [8] 0x5F4120
    virtual void vfunc_28(s32 index, s32 arg); // [10] 0x5F3F84
    virtual void vfunc_2C();                   // [11] 0: --vfe removed it

    /* 0x170 */ UiWidget* slots[8];
    /* 0x190 */ char unk_190[0xA4]; // slot 7 (0x5F44B4) writes here; the table at 0x61DD40 gives the class 0x234
}; // size = 0x234

#endif
