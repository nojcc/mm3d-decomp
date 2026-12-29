// Actor 0x249, one of the actors MM3D added after the N64 game's (its table ends at 0x240). Nothing in the game names
// it. Its profile (0x65DAD0) gives the size and the Init, FUN_004c8100. Written from the game's code.
#ifndef MM3D_Z_ACTOR_249_H
#define MM3D_Z_ACTOR_249_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*Unk4C8100ActionFunc)(struct Unk4C8100* self, PlayState* play);

typedef struct Unk4C8100 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ Unk4C8100ActionFunc actionFunc;
    /* 0x254 */ Unk4C8100ActionFunc drawFunc; // called by its Draw, 0x4E1528
    /* 0x258 */ s16 timer;
    /* 0x25A */ char unk_25A[0x6];
    /* 0x260 */ void* model;
} Unk4C8100; // size = 0x264

void FUN_00525f60(Unk4C8100* self, PlayState* play); // 0x525F60
void FUN_00544ba8(Unk4C8100* self, PlayState* play); // 0x544BA8
void FUN_004c8100(Unk4C8100* self, PlayState* play); // 0x4C8100: Init
void FUN_004c81e4(Actor* thisx, PlayState* play);    // 0x4C81E4: Destroy
void FUN_00508664(Unk4C8100* self, PlayState* play); // 0x508664: draws the model

#ifdef __cplusplus
}
#endif

#endif
