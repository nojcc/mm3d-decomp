// An object that owns a kernel handle: FUN_005c718c runs FUN_00151b44 on it, then closes the handle.
#ifndef MM3D_UNK_5C718C_H
#define MM3D_UNK_5C718C_H

#include "global.h"

typedef struct Unk5C718C {
    /* 0x0 */ u32 handle;
    /* 0x4 */ u8 unk_4; // FUN_00151b44 reads it
} Unk5C718C;

#endif
