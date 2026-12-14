// A vase. The draw copies the actor's model matrix and, when a model is set, draws it.
#ifndef MM3D_Z_EN_VASE_H
#define MM3D_Z_EN_VASE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnVase {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ void* model;
} EnVase;

void FUN_004c7334(Actor* thisx, PlayState* play); // 0x4C7334, oot3d's EnVase_Draw

#ifdef __cplusplus
}
#endif

#endif
