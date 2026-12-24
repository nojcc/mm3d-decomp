// The actor FUN_0044d95c draws: a spark that shrinks until its timer runs out (FUN_0024c920). Written from the game's
// code.
#ifndef MM3D_UNK_44D95C_H
#define MM3D_UNK_44D95C_H

#include "global.h"

typedef void (*Unk44D95CActionFunc)(struct Unk44D95C* self, PlayState* play);

typedef struct Unk44D95C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ void* model;
    /* 0x210 */ Unk44D95CActionFunc actionFunc;
    /* 0x214 */ u16 timer;
} Unk44D95C;

#endif
