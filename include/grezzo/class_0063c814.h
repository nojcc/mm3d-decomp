// The class whose vtable address point is 0x63C814 (header at 0x63C80C). No assert string names it. It derives from
// the class at 0x63AB30 and is the base of the classes at 0x63C138 to 0x63C288: their destructors end by calling
// its destructor (0x5FD894), and their slot 7 calls its slot 7 (0x5FD750) first. The destructor is not defined
// here, so no file emits its vtable.
#ifndef MM3D_CLASS_0063C814_H
#define MM3D_CLASS_0063C814_H

#include "grezzo/class_0063ab30.h"

struct Unk63C814 : Unk63AB30 {
    Unk63C814();                      // 0x5FD870
    virtual ~Unk63C814();             // [0] 0x5FD894, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5FD538
    virtual void vfunc_0C();          // [3] 0x5FD858
    virtual void vfunc_14();          // [5] 0x5FD558
    virtual void vfunc_18();          // [6] 0x5FD594
    virtual void vfunc_1C(void* arg); // [7] 0x5FD750
    virtual void vfunc_20();          // [8] 0x5FD590
    virtual void vfunc_24(void* arg); // [9] 0x5FD7FC

    /* 0x16C */ u32 unk_16C;
}; // size = 0x170

extern "C" {
void* UiLayout_FindWidget(void* layout, const char* name);    // 0x13BE50
void FUN_0019294c(void* player);                              // 0x19294C
void UiWidget_SetLayout(void* widget, void* layout);          // 0x15120C
void* FUN_001598a0(void* layout, const char* name, s32 flag); // 0x1598A0
}

#endif
