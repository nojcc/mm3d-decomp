// The Snapper. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Kame/z_en_kame.h, as far as
// it is used.
#ifndef MM3D_Z_EN_KAME_H
#define MM3D_Z_EN_KAME_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKame;

typedef void (*EnKameActionFunc)(struct EnKame*, PlayState*);

// MM3D's animation indices for the Snapper's skeleton, where mm passes the animation itself.
#define ENKAME_ANIM_DEATH 3

typedef struct EnKame {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime snapperSkelAnime;
    /* 0x280 */ char unk_280[0xA20];
    /* 0xCA0 */ EnKameActionFunc actionFunc;
    /* 0xCA4 */ char unk_CA4[0x2];
    /* 0xCA6 */ s16 timer;
    /* 0xCA8 */ char unk_CA8[0xA0];
    /* 0xD48 */ ColliderCylinder collider;
} EnKame;

void EnKame_Draw(Actor* thisx, PlayState* play);              // 0x3D0D3C
void EnKame_DrawSpikedSnapper(Actor* thisx, PlayState* play); // 0x4CB1B0
void EnKame_Dead(EnKame* self, PlayState* play);              // 0x54E850
void EnKame_SetupDead(EnKame* self, PlayState* play);         // 0x2F93C8

#ifdef __cplusplus
}
#endif

#endif
