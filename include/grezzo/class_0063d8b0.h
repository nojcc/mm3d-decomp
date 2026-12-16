// The class whose vtable address point is 0x63D8B0 (header at 0x63D8A8). No assert string names it.
// Unk63D940 with a byte and a big-endian word of value; the word gives two counts.
#ifndef MM3D_CLASS_0063D8B0_H
#define MM3D_CLASS_0063D8B0_H

#include "grezzo/class_0063d940.h"

struct Unk63D8B0 : Unk63D940 {
    s32 Parse(const u8* data, u32 size); // [0] 0x60962C
    bool Equals(const Unk63D940* other); // [2] 0x613C00
    void Copy(const Unk63D940* other);   // [3] 0x60969C

    /* 0x18 */ u8 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
};

#endif
