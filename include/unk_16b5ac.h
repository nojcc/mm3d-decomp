// A ring, as far as FUN_0016b574, FUN_0016b5ac and FUN_00181f5c read it.
#ifndef MM3D_UNK_16B5AC_H
#define MM3D_UNK_16B5AC_H

#include "global.h"

struct Unk16B5AC {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 capacity;
    /* 0x0C */ char unk_0C[0x28];
    /* 0x34 */ s32 head;
    /* 0x38 */ s32 count;
};

#endif
