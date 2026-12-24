// The state of the infrared connection at 0x6B0970, as far as the functions that use it show.
#ifndef MM3D_UNK_6B0970_H
#define MM3D_UNK_6B0970_H

#include "types.h"

typedef struct Unk6B0970Sub {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
} Unk6B0970Sub;

typedef struct Unk6B0970 {
    /* 0x0 */ bool initialized; // cleared by FUN_001cb5f4
    /* 0x1 */ char unk_1[0xB];
    /* 0xC */ Unk6B0970Sub* unk_C;
} Unk6B0970;

extern "C" {
extern Unk6B0970 D_006B0970;
}

#endif
