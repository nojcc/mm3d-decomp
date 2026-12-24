// Actor 0x243, one of the actors MM3D added after the N64 game's (its table ends at 0x240). Nothing in the game names
// it. Its profile (0x65E184) gives the size, the update, FUN_004d63b4, and the draw, FUN_004d6380. Written from the
// game's code.
#ifndef MM3D_Z_ACTOR_243_H
#define MM3D_Z_ACTOR_243_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Unk4D63B4 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model; // the draw reads it
} Unk4D63B4;                 // size = 0x210

void FUN_004d6380(Actor* thisx, PlayState* play); // 0x4D6380: Draw
void FUN_004d63b4(Actor* thisx, PlayState* play); // 0x4D63B4: Update

#ifdef __cplusplus
}
#endif

#endif
