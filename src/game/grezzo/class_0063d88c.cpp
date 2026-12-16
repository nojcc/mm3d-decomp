/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63D88C. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. Decode, its first virtual, is defined here, so this file
 * emits the vtable. */
#include "grezzo/class_0063d88c.h"

u32 Unk63D88C::Decode(const void* src, u32 size, u32* outLen) {
    u32 len;

    if (outLen == NULL) {
        outLen = &len;
    }
    *outLen = 0;
    if (src == NULL || size == 0) {
        return 0;
    }
    *outLen = 1;
    return *(const s8*)src;
}

u32 Unk63D88C::Encode(void* dst, u32 size, u32 c) {
    if (dst == NULL || c >= 0x80 || size == 0) {
        return 0;
    }
    *(u8*)dst = c;
    return 1;
}
