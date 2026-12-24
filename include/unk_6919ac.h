// The four functions at 0x6919AC, which FUN_001f45dc fills in.
#ifndef MM3D_UNK_6919AC_H
#define MM3D_UNK_6919AC_H

#include "global.h"

typedef struct Unk6919AC {
    /* 0x0 */ void (*unk_0)(void* arg0, void* arg1);
    /* 0x4 */ void (*unk_4)(void* arg0, void* arg1);
    /* 0x8 */ void (*unk_8)(void* arg0, void* arg1);
    /* 0xC */ void (*unk_C)(void* arg0, void* arg1);
} Unk6919AC;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6919AC D_006919AC;

#ifdef __cplusplus
}
#endif

#endif
