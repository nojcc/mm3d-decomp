/* armcc 5.04 b82 matched TU. */
/* The stream at vtable 0x63AD94 (include/grezzo/class_0063ad94.h): its slots 0 and 9 (slot 3, a leaf function, is in
 * class_0063ad94.cpp). No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063ad94.h"

s32 Unk63AD94::Read(s32* readSize, s64 offset, void* buffer, u32 size) {
    if (offset + size > end - start) {
        size = end - start - offset;
    }
    return owner->GetFile(priority)->Read(readSize, offset + start, buffer, size);
}

s32 Unk63AD94::vfunc_24(s32 arg) {
    return owner->vfunc_44(arg);
}
