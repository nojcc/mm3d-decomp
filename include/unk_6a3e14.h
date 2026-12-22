// The graphics events at 0x6A3E14: a function and its argument for each.
#ifndef MM3D_UNK_6A3E14_H
#define MM3D_UNK_6A3E14_H

#include "global.h"

typedef struct Unk6A3E14 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void* funcs[16];
    /* 0x4C */ u32 args[16];
} Unk6A3E14;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6A3E14 D_006A3E14;

#ifdef __cplusplus
}
#endif

#endif
