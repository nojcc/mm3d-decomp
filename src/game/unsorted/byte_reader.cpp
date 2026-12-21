/* armcc 5.04 b82 matched TU. */
/* FUN_001b892c: reads a 2-byte-aligned u16 from a byte stream (cursor at +0x10, bytes left at +0x14, error flag
 * at +0x5), used by Message_DispatchControlCode and 0x1B8828. Written from the game's code; no assert string names
 * the file. The alignment is an inlined helper taking the alignment, which keeps the game's lsr/lsl. */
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

static bool ByteReader_Align(ByteReader* self, u32 align) {
    return ByteReader_Skip(self, ((u32)self->cur + align - 1) / align * align - (u32)self->cur);
}

extern "C" u16 FUN_001b892c(ByteReader* self) {
    u16 value;

    if (!ByteReader_Align(self, 2) || self->remaining < 2 || self->error) {
        self->error = true;
        return 0;
    }
    value = *(u16*)self->cur;
    self->cur += 2;
    self->remaining -= 2;
    return value;
}
