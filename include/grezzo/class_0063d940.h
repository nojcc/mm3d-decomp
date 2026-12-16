// The class whose vtable address point is 0x63D940 (header at 0x63D938). No assert string names it.
// Parse reads its value from a run of bytes and returns how many it took (-1 when they run out); Equals and Copy
// compare and copy the two words at 0x4. 0x63D8B0, 0x63D8D4, 0x63D8F8 and 0x63D91C derive from it: they keep its
// slot 1 and override the others, and their Parse, Equals and Copy inline this class's, so all three are defined here.
#ifndef MM3D_CLASS_0063D940_H
#define MM3D_CLASS_0063D940_H

#include "global.h"

struct Unk63D940 {
    // [0] 0x609994
    virtual s32 Parse(const u8* data, u32 size) {
        if (size == 0) {
            return -1;
        }
        unk_14 = data[0];
        return 1;
    }
    virtual bool vfunc_04(); // [1] 0x613E20
    // [2] 0x613E28
    virtual bool Equals(const Unk63D940* other) {
        return other->unk_04 == unk_04 && other->unk_08 == unk_08;
    }
    // [3] 0x609CB0
    virtual void Copy(const Unk63D940* other) {
        unk_04 = other->unk_04;
        unk_08 = other->unk_08;
    }

    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ char unk_0C[0x8];
    /* 0x14 */ u32 unk_14;
}; // size >= 0x18

#endif
