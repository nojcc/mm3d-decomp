// The four functions at 0x6919AC, which FUN_001f45dc fills in.
#ifndef MM3D_UNK_6919AC_H
#define MM3D_UNK_6919AC_H

#include "global.h"

typedef struct Unk6919AC {
    /* 0x0 */ ActorFunc unk_0; // mm's sPlayerCallInitFunc
    /* 0x4 */ ActorFunc unk_4; // mm's sPlayerCallDestroyFunc
    /* 0x8 */ ActorFunc unk_8; // mm's sPlayerCallUpdateFunc
    /* 0xC */ ActorFunc unk_C; // mm's sPlayerCallDrawFunc
} Unk6919AC;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6919AC D_006919AC;

#ifdef __cplusplus
}
#endif

#endif
