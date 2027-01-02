// The Bomb Shop and Goron shop clerks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sob1/z_en_sob1.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SOB1_H
#define MM3D_Z_EN_SOB1_H

#include "global.h"
#include "game/actors/En_GirlA/z_en_girla.h"
#include "game/actors/En_Zo/z_en_zo.h" // ZORA_LIMB_MAX

#ifdef __cplusplus
// The entries of D_00683870; mm's names. FUN_0036fc14 loads entry 1 (0x36FD78).
typedef enum BombShopkeeperAnimation {
    /* 0 */ BOMB_SHOPKEEPER_ANIM_WALK,
    /* 1 */ BOMB_SHOPKEEPER_ANIM_SIT_AT_COUNTER_START,
    /* 2 */ BOMB_SHOPKEEPER_ANIM_SIT_AT_COUNTER_LOOP
} BombShopkeeperAnimation;

extern AnimationInfoS D_00683870[]; // 0x00683870: mm's sAnimationInfo (animations 3, 1 and 2)
extern "C" {
#endif

#define ENSOB1_GET_SHOPTYPE(thisx) ((thisx)->params & 0x1F)

#define NA_SE_EV_PIRATE_WALK 0x10003C7 // the N64 game's 0x2971 + 0xFFDA56, as NA_SE_EV_KYOJIN_GROAN's

typedef struct EnSob1XZRange {
    /* 0x0 */ f32 xMin;
    /* 0x4 */ f32 xMax;
    /* 0x8 */ f32 zMin;
    /* 0xC */ f32 zMax;
} EnSob1XZRange; // size = 0x10

struct EnSob1;

typedef void (*EnSob1ActionFunc)(struct EnSob1*, PlayState*);
typedef void (*EnSob1BlinkFunc)(struct EnSob1*);

typedef struct EnSob1 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ EnSob1ActionFunc actionFunc;
    /* 0x288 */ EnSob1ActionFunc prevActionFunc; // the browsing function to go back to
    /* 0x28C */ EnSob1ActionFunc changeObjectFunc;
    /* 0x290 */ char unk_290[0x58];
    /* 0x2E8 */ Path* path;
    /* 0x2EC */ s32 waypoint;
    /* 0x2F0 */ s16 delayTimer;
    /* 0x2F2 */ s8 mainObjectSlot;
    /* 0x2F3 */ s8 unusedObjectSlot;
    /* 0x2F4 */ s8 shopkeeperAnimObjectSlot;
    /* 0x2F5 */ char unk_2F5[0x1];
    /* 0x2F6 */ s16 unk_2F6; // the angle FUN_00318768 turns limb 9 by
    /* 0x2F8 */ s16 headRotTarget;
    /* 0x2FA */ char unk_2FA[0x2];
    /* 0x2FC */ SkelJoint jointTable[22];
    /* 0x774 */ SkelJoint morphTable[22];
    /* 0xBEC */ s16 eyeTexIndex;
    /* 0xBEE */ s16 blinkTimer;
    /* 0xBF0 */ EnSob1BlinkFunc blinkFunc;
    /* 0xBF4 */ EnGirlA* items[3]; // on the shelf as 2 1 0
    /* 0xC00 */ s32 stickAccumX;
    /* 0xC04 */ char unk_C04[0x4];
    /* 0xC08 */ u8 unk_C08; // MM3D's: the cursor moves left or right only while it is set
    /* 0xC09 */ char unk_C09[0xB];
    /* 0xC14 */ f32 unk_C14; // FUN_003b75b8's scale
    /* 0xC18 */ char unk_C18[0x15];
    /* 0xC2D */ u8 drawCursor;
    /* 0xC2E */ u8 cursorIndex;
    /* 0xC2F */ char unk_C2F[0x1];
    /* 0xC30 */ StickDirectionPrompt stickLeftPrompt;
    /* 0xC68 */ StickDirectionPrompt stickRightPrompt;
    /* 0xCA0 */ char unk_CA0[0xA];
    /* 0xCAA */ s16 cutsceneState;
    /* 0xCAC */ s16 csId;
    /* 0xCAE */ s16 lookFowardCsId;
    /* 0xCB0 */ s16 lookToShelfCsId;
    /* 0xCB2 */ s16 lookToShopkeeperCsId;
    /* 0xCB4 */ char unk_CB4[0x4];
    /* 0xCB8 */ f32 shopItemSelectedTween;
    /* 0xCBC */ char unk_CBC[0x4];
    /* 0xCC0 */ u16 welcomeTextId;
    /* 0xCC2 */ char unk_CC2[0x4];
    /* 0xCC6 */ s8 wasTalkedToWhileWalking; // a u8 in mm; EnSob1_Idle matches with an s8
    /* 0xCC7 */ char unk_CC7[0x1];
    /* 0xCC8 */ EnSob1XZRange posXZRange;
    /* 0xCD8 */ s16 shopType;
    /* 0xCDA */ char unk_CDA[0x2];
    /* 0xCDC */ Model* unk_CDC[4]; // the cursor's models (FUN_003b75b8)
    /* 0xCEC */ char unk_CEC[0x8];
    /* 0xCF4 */ Vec3f cursorPos;
} EnSob1;

typedef enum EnSob1CutsceneState {
    /* 0 */ ENSOB1_CUTSCENESTATE_STOPPED,
    /* 1 */ ENSOB1_CUTSCENESTATE_WAITING,
    /* 2 */ ENSOB1_CUTSCENESTATE_PLAYING
} EnSob1CutsceneState;

typedef enum EnSob1ShopType {
    /* 0 */ ZORA_SHOP,
    /* 1 */ GORON_SHOP,
    /* 2 */ BOMB_SHOP,
    /* 3 */ GORON_SHOP_SPRING
} EnSob1ShopType;
s32 FUN_00318768(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx);          // 0x318768
void FUN_003b75b8(PlayState* play, Model** models, Vec3f* pos, u8 draw, f32 scale); // 0x3B75B8
void FUN_004b9bdc(PlayState* play, EnSob1* self);                                   // 0x4B9BDC
void EnSob1_ZoraShopkeeper_Init(EnSob1* self, PlayState* play);                     // 0x3DD548
void EnSob1_ZoraShopkeeper_Draw(Actor* thisx, PlayState* play);                     // 0x247564

void EnSob1_Walk(EnSob1* self, PlayState* play);               // 0x2EAD1C
void FUN_0036fc14(EnSob1* self, PlayState* play);              // 0x36FC14, mm's EnSob1_EndWalk
void FUN_0026992c(EnSob1* self, PlayState* play);              // 0x26992C, where mm sets EnSob1_SetupIdle
void EnSob1_StartShopping(PlayState* play, EnSob1* self);      // 0x40E484
void EnSob1_ContinueShopping(EnSob1* self, PlayState* play);   // 0x4AB6CC
void EnSob1_BuyItemWithFanfare(EnSob1* self, PlayState* play); // 0x3B4D98
void EnSob1_SetupItemPurchased(EnSob1* self, PlayState* play); // 0x3DC0E4
void EnSob1_ItemPurchased(EnSob1* self, PlayState* play);      // 0x3B5160
void EnSob1_UpdateCursorPos(PlayState* play, EnSob1* self);    // 0x48A688
void EnSob1_BrowseShelf(EnSob1* self, PlayState* play);        // 0x46817C
void FUN_003b4df4(EnSob1* self, PlayState* play);              // 0x3B4DF4
void EnSob1_Blink(EnSob1* self);                               // 0x29A8C0

extern u16 sFacingShopkeeperTextIds[]; // 0x00683830

void EnSob1_FaceShopkeeper(EnSob1* self, PlayState* play); // 0x3B4ECC
void EnSob1_EndInteraction(PlayState* play, EnSob1* self); // 0x3DC29C

void EnSob1_PositionSelectedItem(EnSob1* self);                              // 0x3B57BC
void EnSob1_SetupStartShopping(PlayState* play, EnSob1* self, u8 skipHello); // 0x3DE088
u16 EnSob1_GetWelcome(EnSob1* self, PlayState* play);                        // 0x4C5288
void EnSob1_SelectItem(EnSob1* self, PlayState* play);                       // 0x36F610
void EnSob1_BombShopkeeper_EndInteraction(EnSob1* self, PlayState* play);    // 0x46A8A0

// mm's EnSob1_GoronShopkeeper_Init, and the draw it sets.
void FUN_003daa74(EnSob1* self, PlayState* play); // 0x3DAA74
void FUN_00245c98(Actor* thisx, PlayState* play); // 0x245C98

struct Unk2B5014;
s32 FUN_002b5014(PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk2B5014* self); // 0x2B5014

static inline void EnSob1_SetupAction(EnSob1* self, EnSob1ActionFunc action) {
    self->actionFunc = action;
}

#ifdef __cplusplus
}
#endif

#endif
