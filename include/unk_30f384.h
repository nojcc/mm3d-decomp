// An actor whose type is not known, as far as FUN_0030f338 and FUN_0030f384 read it.
#ifndef MM3D_UNK_30F384_H
#define MM3D_UNK_30F384_H

#include "global.h"

struct Unk30F384;

typedef void (*Unk30F384ActionFunc)(struct Unk30F384* self, PlayState* play);

typedef struct Unk30F384 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ Unk30F384ActionFunc actionFunc;
} Unk30F384;

#endif
