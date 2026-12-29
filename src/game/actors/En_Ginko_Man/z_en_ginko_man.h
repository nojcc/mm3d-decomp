// The bank teller in West Clock Town. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ginko_Man/z_en_ginko_man.h and .c, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GINKO_MAN_H
#define MM3D_Z_EN_GINKO_MAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGinkoMan;

typedef void (*EnGinkoManActionFunc)(struct EnGinkoMan*, PlayState*);

typedef struct EnGinkoMan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x680];
    /* 0x904 */ EnGinkoManActionFunc actionFunc;
    /* 0x908 */ Vec3s headRot;
    /* 0x90E */ Vec3s torsoRot;
    /* 0x914 */ s16 curTextId;
    /* 0x916 */ s16 serviceFee;
    /* 0x918 */ s16 choiceDepositWithdrawl;
    /* 0x91A */ s16 isNewAccount;
    /* 0x91C */ s16 isStampChecked;
    /* 0x91E */ s16 previousBankValue;
    /* 0x920 */ s16 animTimer;
} EnGinkoMan;

// mm's GinkoAnimation, sAnimationInfo's indices.
typedef enum {
    /* 0 */ GINKO_ANIM_LEGSMACKING,
    /* 1 */ GINKO_ANIM_SITTING,
    /* 2 */ GINKO_ANIM_REACHING,
    /* 3 */ GINKO_ANIM_AMAZED,
    /* 4 */ GINKO_ANIM_ADVERTISING, // looking around for customers
    /* 5 */ GINKO_ANIM_MAX
} GinkoAnimation;

// mm's sAnimationInfo in z_en_ginko_man.c.
extern AnimationInfo sEnGinkoManAnimationInfo[]; // 0x00676E5C

#define WEEKEVENTREG_RECEIVED_BANK_WALLET_UPGRADE PACK_WEEKEVENTREG_FLAG(10, 0x08)
#define WEEKEVENTREG_RECEIVED_BANK_HEART_PIECE PACK_WEEKEVENTREG_FLAG(59, 0x08)

void EnGinkoMan_SetupDialogue(EnGinkoMan* self);               // 0x4CAD20
void EnGinkoMan_SetupIdle(EnGinkoMan* self);                   // 0x4E9E5C
void FUN_0049d314(EnGinkoMan* self, PlayState* play);          // 0x49D314, mm's EnGinkoMan_Idle
void FUN_004263a8(EnGinkoMan* self, PlayState* play);          // 0x4263A8, mm's EnGinkoMan_Dialogue
void EnGinkoMan_BankAward(EnGinkoMan* self, PlayState* play);  // 0x45905C
void EnGinkoMan_BankAward2(EnGinkoMan* self, PlayState* play); // 0x4CAC04
void EnGinkoMan_Stamp(EnGinkoMan* self, PlayState* play);      // 0x3CEAA0
void FUN_00458f9c(Actor* thisx, PlayState* play);              // 0x458F9C, mm's EnGinkoMan_Destroy

#ifdef __cplusplus
}
#endif

#endif
