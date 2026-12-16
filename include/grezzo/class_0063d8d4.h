// The class whose vtable address point is 0x63D8D4 (header at 0x63D8CC). No assert string names it.
// Unk63D940 with a byte, four big-endian halfwords and two more bytes of value.
#ifndef MM3D_CLASS_0063D8D4_H
#define MM3D_CLASS_0063D8D4_H

#include "grezzo/class_0063d940.h"

struct Unk63D8D4 : Unk63D940 {
    s32 Parse(const u8* data, u32 size); // [0] 0x6096C8
    bool Equals(const Unk63D940* other); // [2] 0x613C5C
    void Copy(const Unk63D940* other);   // [3] 0x609750

    /* 0x18 */ u8 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
};

#endif
