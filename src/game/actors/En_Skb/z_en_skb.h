// The Stalchild, the skeleton that rises from the ground. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Skb/z_en_skb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SKB_H
#define MM3D_Z_EN_SKB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSkb;

typedef void (*EnSkbActionFunc)(struct EnSkb*, PlayState*);

typedef struct EnSkb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
} EnSkb;

void func_80995A30(EnSkb* self);                                // 0x367E1C
void func_809947B0(PlayState* play, EnSkb* self, Vec3f* inPos); // 0x374DF4
void func_80994DA8(EnSkb* self, PlayState* play);               // 0x2EEDC0
void func_809960AC(EnSkb* self, PlayState* play);               // 0x2B7124

#ifdef __cplusplus
}
#endif

#endif
