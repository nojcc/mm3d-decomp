// The kinds of an actor at 0x65C534, by its parameters' low four bits.
#ifndef MM3D_UNK_65C534_H
#define MM3D_UNK_65C534_H

#include "global.h"

typedef struct Unk65C534 {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ s16 unk_0A; // 0 or more: the actor has collision
    /* 0x0C */ char unk_0C[0x8];
    /* 0x14 */ void (*func)(struct Actor* thisx, struct PlayState* play);
    /* 0x18 */ s32 unk_18;
} Unk65C534; // size = 0x1C

#ifdef __cplusplus
extern "C" {
#endif

extern Unk65C534 D_0065C534[];

#ifdef __cplusplus
}
#endif

#endif
