// The class whose vtable address point is 0x63AAE8 (header at 0x63AAE0): the UiWidget factory, as Unk63AAFC
// (include/grezzo/class_0063aafc.h) is Unk63AB30's. It constructs a UiWidget (0x13C bytes; constructor 0x5C5770) in
// memory it is given, once the memory is large enough, and destroys one. No assert string names it.
#ifndef MM3D_CLASS_0063AAE8_H
#define MM3D_CLASS_0063AAE8_H

#include "global.h"

struct UiWidget;

struct Unk63AAE8 {
    virtual u32 FUN_0060ad28(void* arg);                        // [0] 0x60AD28: a UiWidget's size, 0x13C
    virtual void* FUN_005c4f00(void* mem, u32 size, void* arg); // [1] 0x5C4F00: NULL if mem is NULL or smaller
    virtual void FUN_005c4f3c(struct UiWidget* obj);            // [2] 0x5C4F3C: the widget's virtual destructor
};

#endif
