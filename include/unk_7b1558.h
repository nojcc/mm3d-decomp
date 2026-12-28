// The object at 0x7B1558, as far as FUN_004ec7ac stores to it.
#ifndef MM3D_UNK_7B1558_H
#define MM3D_UNK_7B1558_H

#include "global.h"
#include "unk_139824.h"

typedef struct Unk7B1558 {
    /* 0x00 */ u8 isReady; // FUN_00110f94 has set the heaps up
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ Unk139824 unk_04; // for 0x20000
    /* 0x30 */ Unk139824 unk_30; // for 0x30000
} Unk7B1558;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk7B1558 D_007B1558;

#ifdef __cplusplus
}
#endif

#endif
