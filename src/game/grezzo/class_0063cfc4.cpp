/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CFC4. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. Decode, its first virtual, is NON_MATCHING, so the vtable
 * isn't emitted yet. */
#include "grezzo/class_0063cfc4.h"

#ifdef NON_MATCHING
// 12 words off. The game builds the code point a byte at a time: the plane plus one, then (hi & 0x3F) << 2 with
// bits 8-9 of lo, then lo's low byte, with r4 pushed as a temporary. Writing those three bytes as locals gives the
// same instructions in other registers (23 off); bitfield unions are 15 off.
u32 Unk63CFC4::Decode(const void* src, u32 size, u32* outLen) {
    u32 len;
    const u16* s = (const u16*)src;
    u16 hi;
    u16 lo;

    if (outLen == NULL) {
        outLen = &len;
    }
    *outLen = 0;
    if (s == NULL || size < 2) {
        return 0;
    }
    hi = s[0];
    if ((hi & 0xFC00) != 0xD800) {
        *outLen = 2;
        return hi;
    }
    if (size < 4) {
        return 0;
    }
    lo = s[1];
    if ((lo & 0xFC00) != 0xDC00) {
        return 0;
    }
    *outLen = 4;
    return ((((hi >> 6) & 0xF) + 1) << 16) | ((hi & 0x3F) << 10) | (lo & 0x3FF);
}

// 11 words off: the game subtracts 1 from the plane before shifting it into the high surrogate; armcc folds it
// into a subtraction of 0x40 after the shift. Bitfield unions are 17 off.
u32 Unk63CFC4::Encode(void* dst, u32 size, u32 c) {
    u16* d = (u16*)dst;

    if (d == NULL) {
        return 0;
    }
    if (c < 0x10000) {
        if (size < 2) {
            return 0;
        }
        d[0] = c;
        return 2;
    }
    if (size < 4) {
        return 0;
    }
    d[0] = 0xD800 | ((((c >> 16) & 0x1F) - 1) << 6) | ((c >> 10) & 0x3F);
    d[1] = 0xDC00 | (c & 0x3FF);
    return 4;
}
#endif
