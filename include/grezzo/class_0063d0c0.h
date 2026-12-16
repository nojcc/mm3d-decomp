// The class whose vtable address point is 0x63D0C0 (header at 0x63D0B8). No assert string names it.
// A text encoding of one byte a code point, below 0x100.
#ifndef MM3D_CLASS_0063D0C0_H
#define MM3D_CLASS_0063D0C0_H

#include "grezzo/unk_encoding.h"

struct Unk63D0C0 : UnkEncoding {
    u32 Decode(const void* src, u32 size, u32* outLen); // [0] 0x612A5C
    u32 Encode(void* dst, u32 size, u32 c);             // [2] 0x612A90
};

#endif
