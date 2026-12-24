// Actor 0x242, one of the actors MM3D added after the N64 game's (its table ends at 0x240). Nothing in the game names
// it. Its profile (0x66E88C) gives the size and the destroy, FUN_0038f23c. Written from the game's code.
#ifndef MM3D_Z_ACTOR_242_H
#define MM3D_Z_ACTOR_242_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Unk38F23C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* model;
} Unk38F23C; // size = 0x200

void FUN_0038f23c(Actor* thisx, PlayState* play); // 0x38F23C: Destroy

#ifdef __cplusplus
}
#endif

#endif
