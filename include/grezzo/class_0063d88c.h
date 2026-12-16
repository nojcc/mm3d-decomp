// The class whose vtable address point is 0x63D88C (header at 0x63D884). No assert string names it.
// A text encoding of one signed byte a code point, below 0x80 (ASCII).
#ifndef MM3D_CLASS_0063D88C_H
#define MM3D_CLASS_0063D88C_H

#include "grezzo/unk_encoding.h"

struct Unk63D88C : UnkEncoding {
    u32 Decode(const void* src, u32 size, u32* outLen); // [0] 0x613BA8
    u32 Encode(void* dst, u32 size, u32 c);             // [2] 0x613BDC
};

#endif
