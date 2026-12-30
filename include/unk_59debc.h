// What FUN_0059debc makes: the models of its kind.
#ifndef MM3D_UNK_59DEBC_H
#define MM3D_UNK_59DEBC_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Unk59DEBC {
    /* 0x00 */ s32 kind;
    /* 0x04 */ void* lastModel;
    /* 0x08 */ void* models[4];
}; // size = 0x18

void FUN_0059debc(Unk59DEBC* self, Actor* actor, PlayState* play, s32 kind); // 0x59DEBC

#ifdef __cplusplus
}
#endif

#endif
