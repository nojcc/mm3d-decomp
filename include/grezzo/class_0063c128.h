// The class whose vtable address point is 0x63C128 (header at 0x63C120). No assert string names it.
// Its vtable has only the two destructor slots. The message manager has two, at +0x84 and +0x98 (FUN_00126c74).
#ifndef MM3D_CLASS_0063C128_H
#define MM3D_CLASS_0063C128_H

#include "global.h"

struct Unk63C128 {
    virtual ~Unk63C128(); // [0] 0x5F0028, [1] 0 (--vfe removed the deleting one)

    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
}; // size = 0x14

#endif
