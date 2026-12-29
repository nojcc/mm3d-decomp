// Kotake at the potion shop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Trt/z_en_trt.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRT_H
#define MM3D_Z_EN_TRT_H

#include "global.h"
#include "game/actors/En_GirlA/z_en_girla.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTrt;

typedef void (*EnTrtActionFunc)(struct EnTrt*, PlayState*);
typedef void (*EnTrtBlinkFunc)(struct EnTrt*);

typedef enum EnTrtCutsceneState {
    /* 0 */ ENTRT_CUTSCENESTATE_STOPPED,
    /* 1 */ ENTRT_CUTSCENESTATE_WAITING,
    /* 2 */ ENTRT_CUTSCENESTATE_PLAYING_SPECIAL, // Used to do/set extra flags (such as waiting mid animation)
    /* 3 */ ENTRT_CUTSCENESTATE_PLAYING
} EnTrtCutsceneState;

typedef struct EnTrt {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ EnTrtActionFunc actionFunc;
    /* 0x01FC */ EnTrtActionFunc prevActionFunc;
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0xCEA];
    /* 0xF76 */ s16 sleepSoundTimer;
    /* 0x0F78 */ s16 cutsceneState;
    /* 0x0F7A */ char unk_F7A[0x2];
    /* 0x0F7C */ s32 stickAccumX;
    /* 0x0F80 */ char unk_F80[0x4];
    /* 0x0F84 */ EnGirlA* items[3];
    /* 0x0F90 */ u8 cursorIndex;
    /* 0xF91 */ char unk_F91[0x3];
    /* 0xF94 */ StickDirectionPrompt stickLeftPrompt;
    /* 0xFCC */ StickDirectionPrompt stickRightPrompt;
    /* 0x1004 */ f32 shopItemSelectedTween;
    /* 0x1008 */ char unk_1008[0x12];
    /* 0x101A */ s16 blinkTimer;
    /* 0x101C */ s16 eyeTexIndex;
    /* 0x101E */ char unk_101E[0x2];
    /* 0x1020 */ EnTrtBlinkFunc blinkFunc;
    /* 0x1024 */ s16 csId;
    /* 0x1026 */ s16 tmpGetMushroomCsId;
    /* 0x1028 */ char unk_1028[0x1C];
    /* 0x1044 */ u8 drawCursor;
    /* 0x1045 */ char unk_1045[0x1];
    /* 0x1046 */ s16 timer;
    /* 0x1048 */ s16 animIndex;
    /* 0x104A */ u16 textId;
    /* 0x104C */ u16 prevTextId;
    /* 0x104E */ u16 talkOptionTextId;
    /* 0x1050 */ s16 lookForwardCutscene;
    /* 0x1052 */ s16 lookToShelfCsId;
    /* 0x1054 */ s16 lookToShopkeeperCsId;
    /* 0x1056 */ s16 getMushroomCsId;
    /* 0x1058 */ char unk_1058[0x1A];
    /* 0x1072 */ u16 flags;
} EnTrt;

#define ENTRT_GIVEN_MUSHROOM (1 << 1)
#define ENTRT_FULLY_AWAKE (1 << 0)
#define ENTRT_TALKED (1 << 2)
#define CURSOR_INVALID 0xFF
#define NA_SE_EN_KOTAKE_SLEEP 0x1000667 // SFX_FLAG folded in

void EnTrt_Hello(EnTrt* self, PlayState* play);                      // 0x29C230
void EnTrt_Surprised(EnTrt* self, PlayState* play);                  // 0x29C378
void EnTrt_FaceShopkeeper(EnTrt* self, PlayState* play);             // 0x2BB40C
void EnTrt_CannotBuy(EnTrt* self, PlayState* play);                  // 0x2ED448
void EnTrt_TalkToShopkeeper(EnTrt* self, PlayState* play);           // 0x26AFF8
void EnTrt_LookToShelf(EnTrt* self, PlayState* play);                // 0x2BB31C
void EnTrt_OpenThenCloseEyes(EnTrt* self);                           // 0x26B104
void EnTrt_OpenEyesThenSetToBlink(EnTrt* self);                      // 0x548A60
void FUN_0026b0e8(EnTrt* self);                                      // 0x26B0E8: mm's EnTrt_OpenEyes2
void FUN_0026acb0(EnTrt* self, PlayState* play);                     // 0x26ACB0
void EnTrt_StartRedPotionConversation(EnTrt* self, PlayState* play); // 0x2ED8A4
void EnTrt_SetupItemGiven(EnTrt* self, PlayState* play);             // 0x2ED3A0

#define TRT_ANIM_HALF_AWAKE 1 // mm's TrtAnimation
#define TRT_ANIM_SLEEPING 2   // mm's TrtAnimation
#define TRT_ANIM_WAKE_UP 3    // mm's TrtAnimation
#define TRT_ANIM_SURPRISED 4
#define TRT_ANIM_HANDS_ON_COUNTER 5
#define KOTAKE_ANIM_WAKE_UP ((struct AnimationHeader*)4) // mm's gKotakeWakeUpAnim, an index into the skeleton's

// 0x53053C; only EnTrt's functions call it
void EnTrt_ChangeAnim(SkelAnime* skelAnime, AnimationInfoS* animationInfo, s32 animIndex);

#define WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_SHOP PACK_WEEKEVENTREG_FLAG(85, 0x08)

void EnTrt_EndInteraction(PlayState* play, EnTrt* self);         // 0x2ED4EC
void EnTrt_UpdateCursorPos(PlayState* play, EnTrt* self);        // 0x3DD494
void EnTrt_BrowseShelf(EnTrt* self, PlayState* play);            // 0x3B5E94
void EnTrt_ContinueShopping(EnTrt* self, PlayState* play);       // 0x40CEA4
void EnTrt_ItemGiven(EnTrt* self, PlayState* play);              // 0x2BB654
void EnTrt_TryToGiveRedPotion(EnTrt* self, PlayState* play);     // 0x43AC6C
void EnTrt_GiveRedPotionForKoume(EnTrt* self, PlayState* play);  // 0x2ED2EC
void EnTrt_EndConversation(EnTrt* self, PlayState* play);        // 0x29BC54
void EnTrt_ShopkeeperGone(EnTrt* self, PlayState* play);         // 0x26AB7C
void FUN_0052ff3c(EnTrt* self);                                  // 0x52FF3C, mm's EnTrt_Blink
void EnTrt_GivenRedPotionForKoume(EnTrt* self, PlayState* play); // 0x29BB70
void FUN_002470f0(EnTrt* self, PlayState* play);                 // 0x2470F0

void EnTrt_GetMushroom(EnTrt* self, PlayState* play);               // 0x26AE1C
void EnTrt_Goodbye(EnTrt* self, PlayState* play);                   // 0x548978
void EnTrt_StartShopping(PlayState* play, EnTrt* self);             // 0x331B80
void EnTrt_NodOff(EnTrt* self);                                     // 0x548AB0
void EnTrt_BuyItemWithFanfare(EnTrt* self, PlayState* play);        // 0x2BB294
void EnTrt_LookToShopkeeperFromShelf(EnTrt* self, PlayState* play); // 0x20EB34
void EnTrt_PositionSelectedItem(EnTrt* self);                       // 0x3B563C
void FUN_0026b174(EnTrt* self);                                     // 0x26B174: mm's EnTrt_EyesClosed
void EnTrt_BeginInteraction(EnTrt* self, PlayState* play);          // 0x247134
void EnTrt_IdleSleeping(EnTrt* self, PlayState* play);              // 0x2ED5CC
void EnTrt_IdleAwake(EnTrt* self, PlayState* play);                 // 0x2BB7A0
void EnTrt_PayForMushroom(EnTrt* self, PlayState* play);            // 0x5489F4

typedef struct EnTrtShopItem {
    /* 0x00 */ s16 shopItemId;
    /* 0x02 */ Vec3s spawnPos;
} EnTrtShopItem;                   // size = 0x8
extern EnTrtShopItem D_006865A8[]; // mm's sShop

static u16 EnTrt_GetItemTextId(EnTrt* self) {
    EnGirlA* item = self->items[self->cursorIndex];

    if ((item->actor.params == SI_POTION_BLUE) && !(self->flags & ENTRT_GIVEN_MUSHROOM)) {
        return 0x880;
    }
    return item->actor.textId;
}

static void EnTrt_ResetItemPosition(EnTrt* self) {
    self->shopItemSelectedTween = 0.0f;
    EnTrt_PositionSelectedItem(self);
}

#ifdef __cplusplus
}
#endif

#endif
