// The class whose vtable address point is 0x63C7E4 (header at 0x63C7DC): slot 0 (0x5FCF80) plays sound 0x10007F5 and
// slot 1 (0x5FCF8C) stops it and 0x10007F6; slots 10 and 11 are 0x5FD1A0 and 0x5FD138. No assert string names it.
#ifndef MM3D_CLASS_0063C7E4_H
#define MM3D_CLASS_0063C7E4_H

#include "global.h"

// One of the class's entries, as far as the functions that read it by index do.
struct Unk63C7E4Entry {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02; // FUN_0015ac90
    /* 0x04 */ u32 unk_04; // FUN_0015ac08
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u32 unk_0C; // FUN_0015abf8
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ u8 unk_14_0 : 1; // FUN_00146470
    u8 unk_14_1 : 1;            // FUN_0015aca0
    u8 unk_14_2 : 1;            // FUN_0015acb8
    /* 0x15 */ char unk_15[0x3];
}; // size = 0x18

struct Unk63C7E4 {
    virtual void vfunc_00(); // [0] 0x5FCF80: Audio_PlaySfx(0x10007F5)
    virtual void vfunc_04(); // [1] 0x5FCF8C: stops 0x10007F5 and 0x10007F6

    /* 0x04 */ char unk_004[0x2C];
    /* 0x30 */ Unk63C7E4Entry entries[1]; // the count is not known
};

#endif
