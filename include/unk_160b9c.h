// The object FUN_0015e814 sets up and FUN_00160b9c allocates a buffer for, from the arena at +0x114.
#ifndef MM3D_UNK_160B9C_H
#define MM3D_UNK_160B9C_H

#include "global.h"

typedef struct Unk160B9CDst {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void* buf;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ u16 unk_10;
} Unk160B9CDst;

typedef struct Unk160B9C {
    /* 0x000 */ char unk_000[0x104];
    /* 0x104 */ void* unk_104;
    /* 0x108 */ void* unk_108;
    /* 0x10C */ char unk_10C[0x8];
    /* 0x114 */ char tha[0x4]; // a TwoHeadArena
    /* 0x118 */ char unk_118[0x24];
    /* 0x13C */ u8 unk_13C;
    /* 0x13D */ char unk_13D[0x21B];
    /* 0x358 */ Unk160B9CDst unk_358;
} Unk160B9C;

#endif
