// The Bomb Shop Lady. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Baba/z_en_baba.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BABA_H
#define MM3D_Z_EN_BABA_H

#include "global.h"
#include "game/actors/En_Sob1/z_en_sob1.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBaba;

typedef void (*EnBabaActionFunc)(struct EnBaba*, PlayState*);

typedef struct EnBaba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnSob1* bombShopkeeper;
    /* 0x1FC */ EnBabaActionFunc actionFunc;
    /* 0x200 */ char unk_200[0x4];
    /* 0x204 */ SkelAnime skelAnime;
    /* 0x290 */ char unk_290[0x5B0];
    /* 0x840 */ ColliderCylinder collider;
    /* 0x898 */ u16 textId;
    /* 0x89A */ u8 msgFading;
    /* 0x89B */ char unk_89B[0x1];
    /* 0x89C */ struct Path* path;
    /* 0x8A0 */ s16 waypoint;
    /* 0x8A2 */ char unk_8A2[0x22];
    /* 0x8C4 */ Vec3s headRot;
    /* 0x8CA */ Vec3s torsoRot;
    /* 0x8D0 */ char unk_8D0[0x12];
    /* 0x8E2 */ s16 fidgetTableY[14];
    /* 0x8FE */ s16 fidgetTableZ[14];
    /* 0x91A */ char unk_91A[0xC0];
    /* 0x9DA */ u16 stateFlags;
} EnBaba;

#define BOMB_SHOP_LADY_STATE_END_CONVERSATION (1 << 0)
#define BOMB_SHOP_LADY_STATE_AUTOTALK (1 << 3)
#define BOMB_SHOP_LADY_STATE_GIVE_BLAST_MASK (1 << 5)
#define BOMB_SHOP_LADY_STATE_GAVE_BLAST_MASK (1 << 6)

// sEnBabaAnimationInfo's entries (mm's BombShopLadyAnimation).
#define BOMB_SHOP_LADY_ANIM_WALKING_HOLDING_BAG 2

// mm's sAnimationInfo in z_en_baba.c.
extern AnimationInfo sEnBabaAnimationInfo[]; // 0x00670788

void EnBaba_HandleConversation(EnBaba* self, PlayState* play);                        // 0x29C8C0
void FUN_0035320c(Actor* thisx, PlayState* play);                                     // 0x35320C, mm's EnBaba_Destroy
void EnBaba_Talk(EnBaba* self, PlayState* play);                                      // 0x2B49C8
void EnBaba_FollowSchedule(EnBaba* self, PlayState* play);                            // 0x2B4444
void EnBaba_Idle(EnBaba* self, PlayState* play);                                      // 0x2D8340
void EnBaba_GiveBlastMask(EnBaba* self, PlayState* play);                             // 0x2B43E4
s32 EnBaba_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x535308

#ifdef __cplusplus
}
#endif

#endif
