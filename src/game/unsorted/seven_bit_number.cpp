/* armcc 5.04 b82 matched TU. */
/* FUN_001c5a00 (0x1C5A00): reads a number stored in up to four bytes of seven bits. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001c5a00(const u8* src, u32* value, s32* pos, s32 end) {
    if (*pos == end) {
        return false;
    }
    u8 byte = *src++;
    (*pos)++;
    if (!(byte & 0x80)) {
        *value = byte;
        return true;
    }
    if (*pos == end) {
        return false;
    }
    *value = (byte & 0x7F) << 7;
    byte = *src++;
    (*pos)++;
    if (!(byte & 0x80)) {
        *value |= byte;
        return true;
    }
    if (*pos == end) {
        return false;
    }
    *value = (*value | (byte & 0x7F)) << 7;
    byte = *src++;
    (*pos)++;
    if (!(byte & 0x80)) {
        *value |= byte;
        return true;
    }
    if (*pos == end) {
        return false;
    }
    *value = (*value | (byte & 0x7F)) << 7;
    *value |= *src;
    (*pos)++;
    return true;
}
}
