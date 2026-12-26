/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B28C (include/grezzo/class_0063b28c.h), which hands out memory from a block: its constructor
 * (0x194028) and slot 2 (0x5D4514). Slot 0 is not defined here, so this file does not emit the vtable. No assert string
 * names the file. Written from the game's code. */
#include "grezzo/class_0063b28c.h"

Unk63B28C::Unk63B28C() : unk_04(0), unk_08(0), unk_0C(0), end(0), cur(0), unk_18(0), unk_1C(0), unk_20(0) {
}

void* Unk63B28C::Alloc(u32 size) {
    u32 ptr = cur;
    u32 next = ptr + size;

    if (end < next) {
        return NULL;
    }
    cur = (next + 31) & ~31;
    return (void*)ptr;
}
