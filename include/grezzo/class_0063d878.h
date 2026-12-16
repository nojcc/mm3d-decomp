// The class whose vtable address point is 0x63D878 (header at 0x63D870). No assert string names it.
// A text encoding of UTF-8: one to four bytes a code point, below 0x200000.
#ifndef MM3D_CLASS_0063D878_H
#define MM3D_CLASS_0063D878_H

#include "grezzo/unk_encoding.h"

struct Unk63D878 : UnkEncoding {
    u32 Decode(const void* src, u32 size, u32* outLen); // [0] 0x613998
    u32 Encode(void* dst, u32 size, u32 c);             // [2] 0x613AAC
};

#endif
