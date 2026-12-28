// The two functions at 0x6A40BC: FUN_0015b908 stores its two arguments there, and 0x1445DC gives it FUN_00158b28,
// which allocates, and FUN_0015942c, which frees.
#ifndef MM3D_UNK_6A40BC_H
#define MM3D_UNK_6A40BC_H

#include "global.h"

typedef struct Unk6A40BC {
    /* 0x0 */ void* (*unk_0)(u32 size);
    /* 0x4 */ void (*unk_4)(void* ptr);
} Unk6A40BC;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6A40BC D_006A40BC;

#ifdef __cplusplus
}
#endif

#endif
