// The class whose vtable address point is 0x63CFD8 (header at 0x63CFD0). No assert string names it.
// A text encoding of four bytes a code point (UTF-32).
#ifndef MM3D_CLASS_0063CFD8_H
#define MM3D_CLASS_0063CFD8_H

#include "grezzo/unk_encoding.h"

struct Unk63CFD8 : UnkEncoding {
    u32 Decode(const void* src, u32 size, u32* outLen); // [0] 0x6128F8
    u32 Encode(void* dst, u32 size, u32 c);             // [2] 0x61293C
};

#endif
