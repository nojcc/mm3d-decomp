// The class whose vtable address point is 0x63AAFC (no header words): it constructs a Unk63AB30 in memory it is given,
// once the memory is large enough, and destroys one. No assert string names it (docs/grezzo_classes.md). The vtable
// before it, at 0x63AAE8, does the same for a UiWidget (0x13C bytes; its constructor is 0x5C5770).
#ifndef MM3D_CLASS_0063AAFC_H
#define MM3D_CLASS_0063AAFC_H

#include "grezzo/class_0063ab30.h"

struct Unk63AAFC {
    virtual u32 FUN_0060ad30(void* arg);                        // [0] 0x60AD30: sizeof(Unk63AB30)
    virtual void* FUN_005c4f54(void* mem, u32 size, void* arg); // [1] 0x5C4F54: NULL if mem is NULL or smaller
    virtual void FUN_005c4f94(Unk63AB30* obj);                  // [2] 0x5C4F94
};

#endif
