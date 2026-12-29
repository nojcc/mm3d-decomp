// The Curiosity Shop and Trading Post clerks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ossan/z_en_ossan.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OSSAN_H
#define MM3D_Z_EN_OSSAN_H

#include "global.h"
#include "game/actors/En_GirlA/z_en_girla.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOssan;

// mm's MAX(FSN_LIMB_MAX + 1, ANI_LIMB_MAX)
#define ENOSSAN_LIMB_MAX 17

typedef void (*EnOssanActionFunc)(struct EnOssan*, PlayState*);
typedef void (*EnOssanBlinkFunc)(struct EnOssan*);

typedef struct EnOssan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x1F0];
    /* 0x474 */ EnOssanActionFunc actionFunc;
    /* 0x478 */ EnOssanActionFunc prevActionFunc; // Used to restore back to correct browsing function
    /* 0x47C */ char unk_47C[0x58];
    /* 0x4D4 */ s16 delayTimer;
    /* 0x4D6 */ s8 objectSlot;
    /* 0x4D7 */ char unk_4D7[0x1];
    /* 0x4D8 */ s16 eyeTexIndex;
    /* 0x4DA */ s16 blinkTimer;
    /* 0x4DC */ EnOssanBlinkFunc blinkFunc;
    /* 0x4E0 */ EnGirlA* items[8];
    /* 0x500 */ s32 stickAccumX;
    /* 0x504 */ s32 stickAccumY;
    /* 0x508 */ u8 moveHorizontal;
    /* 0x509 */ char unk_509[0x3];
    /* 0x50C */ Vec3f cursorPos;
    /* 0x518 */ StickPromptColor cursorColor;
    /* 0x528 */ f32 cursorAnimTween;
    /* 0x52C */ u8 cursorAnimState;
    /* 0x52D */ u8 drawCursor;
    /* 0x52E */ u8 cursorIndex;
    /* 0x52F */ char unk_52F[0x1];
    /* 0x530 */ StickDirectionPrompt stickLeftPrompt;
    /* 0x568 */ StickDirectionPrompt stickRightPrompt;
    /* 0x5A0 */ f32 arrowAnimTween;
    /* 0x5A4 */ f32 stickAnimTween;
    /* 0x5A8 */ u8 arrowAnimState;
    /* 0x5A9 */ u8 stickAnimState;
    /* 0x5AA */ char unk_5AA[0x2];
    /* 0x5AC */ f32 shopItemSelectedTween;
    /* 0x5B0 */ s16 lookToShopkeeperCsId;
    /* 0x5B2 */ s16 lookToLeftShelfCsId;
    /* 0x5B4 */ s16 lookToRightShelfCsId;
    /* 0x5B6 */ s16 lookToShopKeeperFromShelfCsId;
    /* 0x5B8 */ s16 csId;
    /* 0x5BA */ s16 cutsceneState;
    /* 0x5BC */ u16 textId;
    /* 0x5BE */ Vec3s headRot;
    /* 0x5C4 */ char unk_5C4[0x6];
    /* 0x5CA */ s16 fidgetTableY[ENOSSAN_LIMB_MAX];
    /* 0x5EC */ s16 fidgetTableZ[ENOSSAN_LIMB_MAX];
    /* 0x60E */ char unk_60E[0x6EA];
    /* 0xCF8 */ s16 animIndex;
    /* 0xCFA */ Vec3s partTimerHeadRot;
    /* 0xD00 */ u16 flags;
    /* 0xD02 */ char unk_D02[0x2];
    /* 0xD04 */ char unk_D04[0x10];
    /* 0xD14 */ char unk_D14[0x4];
    /* 0xD18 */ char unk_D18[0x4];
} EnOssan;

void EnOssan_Blink(EnOssan* self);                               // 0x246A54
void EnOssan_WaitForBlink(EnOssan* self);                        // 0x269B14
void EnOssan_InitShop(EnOssan* self, PlayState* play);           // 0x246720
void EnOssan_ContinueShopping(EnOssan* self, PlayState* play);   // 0x468540
void EnOssan_UpdateCursorPos(PlayState* play, EnOssan* self);    // 0x43A360
void EnOssan_BrowseLeftShelf(EnOssan* self, PlayState* play);    // 0x3DC338
void EnOssan_BrowseRightShelf(EnOssan* self, PlayState* play);   // 0x40C20C
void FUN_002eb468(EnOssan* self, PlayState* play);               // 0x2EB468
void FUN_0032eb84(EnOssan* self, PlayState* play);               // 0x32EB84
void EnOssan_StartShopping(PlayState* play, EnOssan* self);      // 0x3B6BA0
void FUN_002eb0c4(EnOssan* self, PlayState* play);               // 0x2EB0C4, mm's EnOssan_SelectItem
void EnOssan_BuyItemWithFanfare(EnOssan* self, PlayState* play); // 0x32EB28
void FUN_002eb540(EnOssan* self, PlayState* play);               // 0x2EB540, where mm sets EnOssan_CanBuy
void FUN_0036fed4(EnOssan* self, PlayState* play);               // 0x36FED4, where mm sets EnOssan_CannotBuy

void EnOssan_EndInteraction(PlayState* play, EnOssan* self);                   // 0x36FFEC
void EnOssan_BeginInteraction(EnOssan* self, PlayState* play);                 // 0x43A40C
void EnOssan_FaceShopkeeper(EnOssan* self, PlayState* play);                   // 0x32EC5C
void EnOssan_PositionSelectedItem(EnOssan* self);                              // 0x3B571C
void EnOssan_SetupStartShopping(PlayState* play, EnOssan* self, u8 skipHello); // 0x3737A0
void EnOssan_CursorUpDown(EnOssan* self);                                      // 0x32E9C8

#define ENOSSAN_CUTSCENESTATE_STOPPED 0
#define ENOSSAN_CUTSCENESTATE_WAITING 1
#define ENOSSAN_CUTSCENESTATE_PLAYING 2

#define ENOSSAN_CURIOSITY_SHOP_MAN 0
#define ENOSSAN_PART_TIME_WORKER 1

#define LOOKED_AT_PLAYER (1 << 0)
#define END_INTERACTION (1 << 1)

// The animations EnOssan_Hello names, indices into the tables of mm's sAnimationInfoList.
#define ANI_ANIM_STANDING_NORMAL_LOOP_2 1
#define ANI_ANIM_APOLOGY_LOOP 9
#define FSN_ANIM_SLAM_COUNTER_LOOP 11

void EnOssan_Idle(EnOssan* self, PlayState* play); // 0x40C4C0

// mm's ShopItem (z_en_ossan.h); the name is taken by z_en_girla.h's item ids.
typedef struct EnOssanShopItem {
    /* 0x0 */ s16 shopItemId;
    /* 0x2 */ Vec3s spawnPos;
} EnOssanShopItem; // size = 0x8

extern EnOssanShopItem D_0067F868[][8]; // 0x0067F868, mm's sShops
extern f32 D_0067F858[];                // 0x0067F858, mm's sActorScales
extern u16 D_00624DF6[];                // 0x00624DF6, mm's sWelcomeHumanTextIds
extern EnOssanActionFunc D_0067F860[];  // 0x0067F860, mm's sInitFuncs
void FUN_004de8b4(Actor* actor, PlayState* play, void* arg2, void* arg3, void* arg4); // 0x4DE8B4, MM3D's

extern s16 sEnOssanObjectIds[];                     // 0x0067F844, mm's sObjectIds
extern InitChainEntry sEnOssanInitChain[];          // 0x0067F848, mm's sInitChain
extern AnimationInfoS* sEnOssanAnimationInfoList[]; // 0x0067F850, mm's sAnimationInfoList

static inline void EnOssan_SetupAction(EnOssan* self, EnOssanActionFunc action) {
    self->actionFunc = action;
}

#ifdef __cplusplus
}
#endif

#endif
