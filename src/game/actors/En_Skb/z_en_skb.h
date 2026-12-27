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
    /* 0x288 */ char unk_288[0xC0];
    /* 0x348 */ EnSkbActionFunc actionFunc;
    /* 0x34C */ char unk_34C[0xC88];
    /* 0xFD4 */ s16 unk_FD4; // mm's unk_3DC
    /* 0xFD6 */ s16 unk_FD6; // mm's unk_3DE
} EnSkb;

void func_80995A30(EnSkb* self);                                // 0x367E1C
void func_80995818(EnSkb* self, PlayState* play);               // 0x329990
void func_8099571C(EnSkb* self);                                // 0x431FB4
void func_809947B0(PlayState* play, EnSkb* self, Vec3f* inPos); // 0x374DF4
void func_80994DA8(EnSkb* self, PlayState* play);               // 0x2EEDC0
void func_809960AC(EnSkb* self, PlayState* play);               // 0x2B7124

#ifdef __cplusplus
}
#endif

#endif
