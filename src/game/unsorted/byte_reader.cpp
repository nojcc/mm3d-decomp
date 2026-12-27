/* armcc 5.04 b82. FUN_001b892c is NON_MATCHING: see the comment on it. */
/* FUN_001b892c: reads a 2-byte-aligned u16 from a byte stream (cursor at +0x10, bytes left at +0x14, error flag
 * at +0x5), used by Message_DispatchControlCode and 0x1B8828. Written from the game's code; no assert string names
 * the file. */
#include "global.h"

struct ByteReader {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 error;
    /* 0x06 */ char unk_06[0xA];
    /* 0x10 */ u8* cur;
    /* 0x14 */ u32 remaining;
};

static bool ByteReader_Skip(ByteReader* self, u32 size) {
    if (self->remaining < size) {
        self->error = true;
        return false;
    }
    self->cur += size;
    self->remaining -= size;
    return true;
}

#ifdef NON_MATCHING
// 5 words off. It matches with the alignment in a helper of its own that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
extern "C" u16 FUN_001b892c(ByteReader* self) {
    u16 value;

    if (!ByteReader_Skip(self, ((u32)self->cur + 2 - 1) / 2 * 2 - (u32)self->cur) || self->remaining < 2 ||
        self->error) {
        self->error = true;
        return 0;
    }
    value = *(u16*)self->cur;
    self->cur += 2;
    self->remaining -= 2;
    return value;
}
#endif
