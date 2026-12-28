// The list FUN_003c1e7c takes, and the object that keeps one at +0x14.
#ifndef MM3D_UNK_3C1E7C_H
#define MM3D_UNK_3C1E7C_H

#include "global.h"

typedef struct Unk3C1E7C {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void* unk_4;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u16 unk_C;          // the count
    /* 0x10 */ AnimPlayer* unk_10; // an array
} Unk3C1E7C;

typedef struct Unk4192F4 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk3C1E7C unk_14;
} Unk4192F4;

#endif
