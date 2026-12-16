// The class whose vtable address point is 0x63CFC4 (header at 0x63CFBC). No assert string names it.
// A text encoding of UTF-16: two bytes a code point, or four for a surrogate pair.
#ifndef MM3D_CLASS_0063CFC4_H
#define MM3D_CLASS_0063CFC4_H

#include "grezzo/unk_encoding.h"

struct Unk63CFC4 : UnkEncoding {
    u32 Decode(const void* src, u32 size, u32* outLen); // [0] 0x6127F4
    u32 Encode(void* dst, u32 size, u32 c);             // [2] 0x612890
};

#endif
