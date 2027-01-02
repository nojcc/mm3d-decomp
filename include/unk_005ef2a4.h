// The object FUN_005ef2a4 and FUN_005ef304 take: a Unk5DFDDC behind a flag. No name is known.
#ifndef MM3D_UNK_005EF2A4_H
#define MM3D_UNK_005EF2A4_H

#include "global.h"

typedef struct Unk5EF2A4 {
    /* 0x0 */ struct Unk5DFDDC* unk_0;
    /* 0x4 */ u8 unk_4;
} Unk5EF2A4;

#ifdef __cplusplus
extern "C" {
#endif

void FUN_005ef304(Unk5EF2A4* self, MtxF* mtx); // 0x5EF304

#ifdef __cplusplus
}
#endif

#endif
