// An object that owns a kernel handle. Its constructor (FUN_001142e0) duplicates the current thread's handle; its
// destructor (FUN_005c718c) runs FUN_00151b44 on it, then closes the handle.
#ifndef MM3D_UNK_5C718C_H
#define MM3D_UNK_5C718C_H

#include "global.h"

struct Unk5C718C {
    Unk5C718C();  // 0x1142E0
    ~Unk5C718C(); // 0x5C718C

    /* 0x0 */ u32 handle;
    /* 0x4 */ u8 unk_4; // FUN_00151b44 reads it
    /* 0x5 */ u8 unk_5;
};

#endif
