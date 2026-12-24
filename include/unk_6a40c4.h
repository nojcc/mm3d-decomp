// The two functions at 0x6A40C4, which FUN_0019137c and FUN_001ad5c0 call.
#ifndef MM3D_UNK_6A40C4_H
#define MM3D_UNK_6A40C4_H

#include "global.h"

typedef struct Unk6A40C4 {
    /* 0x0 */ void (*unk_0)(void* arg);
    /* 0x4 */ void (*unk_4)(void* arg);
} Unk6A40C4;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6A40C4 D_006A40C4;

#ifdef __cplusplus
}
#endif

#endif
