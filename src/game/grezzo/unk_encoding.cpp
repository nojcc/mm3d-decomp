/* armcc 5.04 b82 matched TU. */
/* The text encodings' shared base (include/grezzo/unk_encoding.h). No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/unk_encoding.h"

u32 UnkEncoding::Count(const void* src, u32 size) {
    u32 count;
    u32 len;

    if (src == NULL) {
        return 0;
    }
    count = 0;
    while (Decode(src, size, &len) != 0) {
        count++;
        src = (const u8*)src + len;
        size -= len;
    }
    return count;
}

u32 FUN_00613968(const UnkEncodedString* str) {
    if (str->data == NULL || str->encoding == NULL) {
        return 0;
    }
    return str->encoding->Count(str->data, str->size);
}
