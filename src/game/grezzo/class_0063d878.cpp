/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63D878. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. Decode, its first virtual, is defined here, so this file
 * emits the vtable. */
#include "grezzo/class_0063d878.h"

u32 Unk63D878::Decode(const void* src, u32 size, u32* outLen) {
    u32 len;
    const u8* s = (const u8*)src;

    if (outLen == NULL) {
        outLen = &len;
    }
    *outLen = 0;
    if (s == NULL || size == 0) {
        return 0;
    }
    if (s[0] < 0x80) {
        *outLen = 1;
        return s[0];
    }
    if (size >= 2 && (s[0] & 0xE0) == 0xC0) {
        *outLen = 2;
        return ((s[0] & 0x1F) << 6) | (s[1] & 0x3F);
    }
    if (size >= 3 && (s[0] & 0xF0) == 0xE0) {
        *outLen = 3;
        return ((s[0] & 0xF) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F);
    }
    if (size >= 4 && (s[0] & 0xF8) == 0xF0) {
        *outLen = 4;
        return ((s[0] & 7) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }
    return 0;
}

u32 Unk63D878::Encode(void* dst, u32 size, u32 c) {
    u8* d = (u8*)dst;

    if (d == NULL) {
        return 0;
    }
    if (c < 0x80) {
        if (size < 1) {
            return 0;
        }
        d[0] = c;
        return 1;
    }
    if (c >= 0x80 && c < 0x800) {
        if (size < 2) {
            return 0;
        }
        d[0] = 0xC0 | ((c >> 6) & 0x1F);
        d[1] = 0x80 | (c & 0x3F);
        return 2;
    }
    if (c >= 0x800 && c < 0x10000) {
        if (size < 3) {
            return 0;
        }
        d[0] = 0xE0 | ((c >> 12) & 0xF);
        d[1] = 0x80 | ((c >> 6) & 0x3F);
        d[2] = 0x80 | (c & 0x3F);
        return 3;
    }
    if (c >= 0x10000 && c < 0x200000) {
        if (size < 4) {
            return 0;
        }
        d[0] = 0xF0 | ((c >> 18) & 7);
        d[1] = 0x80 | ((c >> 12) & 0x3F);
        d[2] = 0x80 | ((c >> 6) & 0x3F);
        d[3] = 0x80 | (c & 0x3F);
        return 4;
    }
    return 0;
}
