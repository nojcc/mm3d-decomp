// Actor 0x251, one of the actors MM3D added after the N64 game's (its table ends at 0x240). Nothing in the game names
// it. Its profile (0x68B60C) gives the size and the destroy, FUN_0048865c. Written from the game's code.
#ifndef MM3D_Z_ACTOR_251_H
#define MM3D_Z_ACTOR_251_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Unk48865C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
} Unk48865C; // size = 0x1FC

void FUN_0048865c(Actor* thisx, PlayState* play); // 0x48865C: Destroy

#ifdef __cplusplus
}
#endif

#endif
