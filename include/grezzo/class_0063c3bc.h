// The class whose vtable address point is 0x63C3BC (header at 0x63C3B4). No assert string names
// it. 0x5F5AE8 is slot 8. The destructor is not defined here, so this file does not emit the vtable.
#ifndef MM3D_CLASS_0063C3BC_H
#define MM3D_CLASS_0063C3BC_H

#include "global.h"

struct Unk63C3BC {
    virtual ~Unk63C3BC();
    virtual void vfunc_20();                   // [8] 0x5F5AE8
    virtual void vfunc_28(s32 index, s32 arg); // [10] 0x5F598C

    /* 0x04 */ char unk_04[0x16C];
    /* 0x170 */ void* slots[4];
    /* 0x180 */ char unk_180[0xB8];
    /* 0x238 */ void* layout;
    /* 0x23C */ void* widget;
};

extern "C" {
void UiWidget_SetLayout(void* widget, void* layout); // 0x15120C
}

#endif
