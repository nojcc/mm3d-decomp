/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B28C (include/grezzo/class_0063b28c.h): slot 2. Slot 0 is not defined here, so this file
 * does not emit the vtable. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063b28c.h"

void* Unk63B28C::Alloc(u32 size) {
    u32 ptr = cur;
    u32 next = ptr + size;

    if (end < next) {
        return NULL;
    }
    cur = (next + 31) & ~31;
    return (void*)ptr;
}
