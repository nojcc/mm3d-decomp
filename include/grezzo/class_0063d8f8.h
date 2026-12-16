// The class whose vtable address point is 0x63D8F8 (header at 0x63D8F0). No assert string names it.
// Unk63D940 with a second byte of value.
#ifndef MM3D_CLASS_0063D8F8_H
#define MM3D_CLASS_0063D8F8_H

#include "grezzo/class_0063d940.h"

struct Unk63D8F8 : Unk63D940 {
    s32 Parse(const u8* data, u32 size); // [0] 0x60979C
    bool Equals(const Unk63D940* other); // [2] 0x613CF8
    void Copy(const Unk63D940* other);   // [3] 0x6097D0

    /* 0x18 */ u32 unk_18;
};

#endif
