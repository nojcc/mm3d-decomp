/* armcc 5.04 b82 matched TU. */
/* UnkEncodedString's constructors: an empty one, one from its three words, and a u16 string in the encoding at
 * 0x656738, with its size in bytes from the Thumb length function at 0x10048A. FUN_0060951c (0x60951C) fills one the
 * second way but returns nothing (callers 0x612E00 and 0x612FEC). Written from the game's code; no assert string names
 * the file. */
#include "global.h"
#include "grezzo/unk_encoding.h"

extern "C" u32 FUN_0010048a(const u16* str); // 0x10048A (Thumb): a u16 string's length
extern "C" UnkEncoding D_00656738;

UnkEncodedString::UnkEncodedString() {
    encoding = NULL;
    data = NULL;
    size = 0;
}

UnkEncodedString::UnkEncodedString(UnkEncoding* encoding, const void* data, u32 size) {
    this->encoding = encoding;
    this->data = data;
    this->size = size;
}

UnkEncodedString::UnkEncodedString(const u16* str) {
    encoding = &D_00656738;
    data = str;
    size = FUN_0010048a(str) * sizeof(u16);
}

extern "C" void FUN_0060951c(UnkEncodedString* text, const u16* str) {
    text->encoding = &D_00656738;
    text->data = str;
    text->size = FUN_0010048a(str) * sizeof(u16);
}
