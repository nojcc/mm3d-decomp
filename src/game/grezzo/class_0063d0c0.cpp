/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63D0C0. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. Decode, its first virtual, is defined here, so this file
 * emits the vtable. */
#include "grezzo/class_0063d0c0.h"

u32 Unk63D0C0::Decode(const void* src, u32 size, u32* outLen) {
    u32 len;

    if (outLen == NULL) {
        outLen = &len;
    }
    *outLen = 0;
    if (src == NULL || size == 0) {
        return 0;
    }
    *outLen = 1;
    return *(const u8*)src;
}

u32 Unk63D0C0::Encode(void* dst, u32 size, u32 c) {
    if (dst == NULL || c >= 0x100 || size == 0) {
        return 0;
    }
    *(u8*)dst = c;
    return 1;
}
