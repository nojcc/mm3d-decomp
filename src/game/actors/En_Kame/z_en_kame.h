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

// EnKame.eyeIndex (mm's, in z_en_kame.c).
#define EN_KAME_EYE_OPEN 0
#define EN_KAME_EYE_HALF_CLOSING 1
#define EN_KAME_EYE_CLOSED 2
#define EN_KAME_EYE_HALF_OPENING 3
#define EN_KAME_EYE_MAX 4
#define ENKAME_ANIM_WALK ((struct AnimationHeader*)0) // mm's gSnapperWalkAnim, an index

typedef struct EnKame {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime snapperSkelAnime;
    /* 0x280 */ char unk_280[0xA20];
    /* 0xCA0 */ EnKameActionFunc actionFunc;
    /* 0xCA4 */ u8 eyeIndex;
    /* 0xCA5 */ u8 drawDmgEffType;
    /* 0xCA6 */ s16 timer;
    /* 0xCA8 */ s16 voiceTimer;
    /* 0xCAA */ char unk_CAA[0x2];
    /* 0xCAC */ s16 targetRotY;
    /* 0xCAE */ s16 angularVelocityY;
    /* 0xCB0 */ char unk_CB0[0x4];
    /* 0xCB4 */ f32 spikesScale;
    /* 0xCB8 */ f32 drawDmgEffAlpha;
    /* 0xCBC */ f32 drawDmgEffScale;
    /* 0xCC0 */ f32 drawDmgEffFrozenSteamScale;
    /* 0xCC4 */ Vec3f targetPos;
    /* 0xCD0 */ char unk_CD0[0x78];
    /* 0xD48 */ ColliderCylinder collider;
} EnKame;

void EnKame_Draw(Actor* thisx, PlayState* play);              // 0x3D0D3C
void EnKame_DrawSpikedSnapper(Actor* thisx, PlayState* play); // 0x4CB1B0
void EnKame_Dead(EnKame* self, PlayState* play);              // 0x54E850
void EnKame_SetupDead(EnKame* self, PlayState* play);         // 0x2F93C8
void EnKame_Walk(EnKame* self, PlayState* play);              // 0x55F1E4
void EnKame_PrepareToAttack(EnKame* self, PlayState* play);   // 0x3BAA94
void EnKame_SetupWalk(EnKame* self);                          // 0x303B94
void EnKame_SetupPrepareToAttack(EnKame* self);               // 0x48FE70
void EnKame_UpdateDamage(EnKame* self, PlayState* play);      // 0x3FD36C

#ifdef __cplusplus
}
#endif

#endif
