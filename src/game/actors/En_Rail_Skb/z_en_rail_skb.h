// The Stalchildren of the Ikana Graveyard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAIL_SKB_H
#define MM3D_Z_EN_RAIL_SKB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRailSkb;

typedef void (*EnRailSkbActionFunc)(struct EnRailSkb*, PlayState*);

#define ENRAILSKB_ANIM_3 3

typedef struct EnRailSkb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC4];
    /* 0x2BC */ SkelAnime skelAnime;
    /* 0x344 */ char unk_344[0x4];
    /* 0x348 */ EnRailSkbActionFunc actionFunc;
    /* 0x34C */ char unk_34C[0xB4];
    /* 0x400 */ s32 unk_2E0; // mm's names, after their offsets there
    /* 0x404 */ s32 unk_2E4;
    /* 0x408 */ s32 unk_2E8;
    /* 0x40C */ f32 drawDmgEffAlpha;
    /* 0x410 */ f32 drawDmgEffScale;
    /* 0x414 */ char unk_414[0xBD4];
    /* 0xFE8 */ s16 drawDmgEffTimer;
    /* 0xFEA */ s16 unk_3F2;
    /* 0xFEC */ char unk_FEC[0xE];
    /* 0xFFA */ u8 unk_402;
} EnRailSkb;

// mm's sAnimationInfo in z_en_rail_skb.c.
extern struct AnimationInfo sEnRailSkbAnimationInfo; // 0x0068221C

void func_80B71314(EnRailSkb* self, PlayState* play); // 0x3D4320
void func_80B714D8(EnRailSkb* self, PlayState* play); // 0x364A58
void func_80B7123C(EnRailSkb* self, PlayState* play); // 0x430C6C

#ifdef __cplusplus
}
#endif

#endif
