// The class whose vtable address point is 0x63D624 (header at 0x63D61C). No assert string names it.
// A text encoding of two bytes a code point, below 0xFFFF (UCS-2).
#ifndef MM3D_CLASS_0063D624_H
#define MM3D_CLASS_0063D624_H

#include "grezzo/unk_encoding.h"

struct Unk63D624 : UnkEncoding {
    u32 Decode(const void* src, u32 size, u32* outLen); // [0] 0x613554
    u32 Encode(void* dst, u32 size, u32 c);             // [2] 0x613598
};

#endif
