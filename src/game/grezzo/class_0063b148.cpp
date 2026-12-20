/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B148 (include/grezzo/class_0063b148.h): slot 4. Slot 0 is not defined here, so this file
 * does not emit the vtable. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063b148.h"
#include <new>

Unk63B148Child* Unk63B148::vfunc_10(void* mem, u32 size, s32 arg2, s32 arg3) {
    Unk63B148Child* child;

    if (!unk_190 || size < sizeof(Unk63B148Child)) {
        return NULL;
    }
    child = new (mem) Unk63B148Child(unk_11C, arg2, arg3, FUN_005d5784, this);
    if (!child->unk_50) {
        return NULL;
    }
    return child;
}
