// The state at 0x6B0840, as far as its getters and setters read it.
#ifndef MM3D_UNK_6B0840_H
#define MM3D_UNK_6B0840_H

#include "global.h"

typedef struct Unk6B0840 {
    /* 0x0 */ char unk_0[0x3];
    /* 0x3 */ u8 unk_3; // FUN_001ee25c sorts it into three classes
    /* 0x4 */ char unk_4[0x8];
    /* 0xC */ void* unk_C;
} Unk6B0840;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6B0840 D_006B0840;

#ifdef __cplusplus
}
#endif

#endif
