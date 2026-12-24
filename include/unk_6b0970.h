// The state of the infrared connection at 0x6B0970, as far as the functions that use it show.
#ifndef MM3D_UNK_6B0970_H
#define MM3D_UNK_6B0970_H

#include "types.h"

typedef struct Unk6B0970Sub {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8; // the connection: 1 connecting, 2 connected, 4 lost
    /* 0x9 */ char unk_9[0x5];
    /* 0xE */ u8 unk_E;
} Unk6B0970Sub;

typedef struct Unk6B0970 {
    /* 0x0 */ bool initialized; // cleared by FUN_001cb5f4
    /* 0x1 */ u8 unk_1;
    /* 0x4 */ s32 readIndex;
    /* 0x8 */ s32 readCount; // packets read and not yet released
    /* 0xC */ Unk6B0970Sub* unk_C;
} Unk6B0970;

extern "C" {
extern Unk6B0970 D_006B0970;
}

#endif
