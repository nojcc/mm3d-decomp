// Actor 0x250, one of the actors MM3D added after the N64 game's (its table ends at 0x240). Nothing in the game names
// it. Its profile (0x68B0F4) gives the size and the Init, FUN_003dbcac. Written from the game's code.
#ifndef MM3D_Z_ACTOR_250_H
#define MM3D_Z_ACTOR_250_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Unk3DBCAC;

typedef void (*Unk3DBCACActionFunc)(struct Unk3DBCAC* self, PlayState* play);

typedef struct Unk3DBCAC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk3DBCACActionFunc actionFunc;
    /* 0x1FC */ f32 unk_1FC;
    /* 0x200 */ f32 unk_200;
} Unk3DBCAC; // size = 0x204

void FUN_003dbcac(Actor* thisx, PlayState* play);    // 0x3DBCAC: Init
void FUN_0056da18(Unk3DBCAC* self, PlayState* play); // 0x56DA18

#ifdef __cplusplus
}
#endif

#endif
