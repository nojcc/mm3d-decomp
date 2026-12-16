/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63D624. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. Decode, its first virtual, is defined here, so this file
 * emits the vtable. */
#include "grezzo/class_0063d624.h"

u32 Unk63D624::Decode(const void* src, u32 size, u32* outLen) {
    u32 len;

    if (outLen == NULL) {
        outLen = &len;
    }
    *outLen = 0;
    if (src == NULL || size < 2) {
        return 0;
    }
    *outLen = 2;
    return *(const u16*)src;
}

u32 Unk63D624::Encode(void* dst, u32 size, u32 c) {
    if (dst == NULL || c >= 0xFFFF || size < 2) {
        return 0;
    }
    *(u16*)dst = c;
    return 2;
}
