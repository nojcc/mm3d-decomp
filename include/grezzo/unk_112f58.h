// The 0x7C-byte entries FUN_00112f58 walks, each with two files read in the background. No assert string names them.
#ifndef MM3D_GREZZO_UNK_112F58_H
#define MM3D_GREZZO_UNK_112F58_H

#include "global.h"

struct Unk639D78;

typedef struct Unk112F58Entry {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 state; // 1 while the files are being read
    /* 0x14 */ Unk639D78* request;
    /* 0x18 */ Unk639D78* request2;
    /* 0x1C */ char unk_1C[0x60];
} Unk112F58Entry;

extern "C" {
void FUN_0012cce0(Unk112F58Entry* self, void* data, u32 size, s32 second); // 0x12CCE0: takes one of the two files
void FUN_00112e9c(Unk112F58Entry* self);                                   // 0x112E9C
}

#endif
