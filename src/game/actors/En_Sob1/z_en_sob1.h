// The Bomb Shop and Goron shop clerks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sob1/z_en_sob1.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SOB1_H
#define MM3D_Z_EN_SOB1_H

#include "global.h"
#include "game/actors/En_GirlA/z_en_girla.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D reads only isEnabled, at mm's offset.
typedef struct StickDirectionPrompt {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ s32 isEnabled;
} StickDirectionPrompt; // size = 0x38

struct EnSob1;

typedef void (*EnSob1ActionFunc)(struct EnSob1*, PlayState*);

typedef struct EnSob1 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ EnSob1ActionFunc actionFunc;
    /* 0x288 */ char unk_288[0x96C];
    /* 0xBF4 */ EnGirlA* items[3]; // on the shelf as 2 1 0
    /* 0xC00 */ char unk_C00[0x2E];
    /* 0xC2E */ u8 cursorIndex;
    /* 0xC2F */ char unk_C2F[0x1];
    /* 0xC30 */ StickDirectionPrompt stickLeftPrompt;
    /* 0xC68 */ StickDirectionPrompt stickRightPrompt;
    /* 0xCA0 */ char unk_CA0[0xA];
    /* 0xCAA */ s16 cutsceneState;
    /* 0xCAC */ s16 csId;
    /* 0xCAE */ char unk_CAE[0x2];
    /* 0xCB0 */ s16 lookToShelfCsId;
    /* 0xCB2 */ s16 lookToShopkeeperCsId;
    /* 0xCB4 */ char unk_CB4[0x4];
    /* 0xCB8 */ f32 shopItemSelectedTween;
    /* 0xCBC */ char unk_CBC[0x4];
    /* 0xCC0 */ u16 welcomeTextId;
    /* 0xCC2 */ char unk_CC2[0x16];
    /* 0xCD8 */ s16 shopType;
} EnSob1;

typedef enum EnSob1CutsceneState {
    /* 0 */ ENSOB1_CUTSCENESTATE_STOPPED,
    /* 1 */ ENSOB1_CUTSCENESTATE_WAITING,
    /* 2 */ ENSOB1_CUTSCENESTATE_PLAYING
} EnSob1CutsceneState;

void EnSob1_Walk(EnSob1* self, PlayState* play);             // 0x2EAD1C
void EnSob1_StartShopping(PlayState* play, EnSob1* self);    // 0x40E484
void EnSob1_ContinueShopping(EnSob1* self, PlayState* play); // 0x4AB6CC
void EnSob1_ItemPurchased(EnSob1* self, PlayState* play);    // 0x3B5160
void EnSob1_UpdateCursorPos(PlayState* play, EnSob1* self);  // 0x48A688
void EnSob1_BrowseShelf(EnSob1* self, PlayState* play);      // 0x46817C
void FUN_003b4df4(EnSob1* self, PlayState* play);            // 0x3B4DF4

extern u16 sFacingShopkeeperTextIds[]; // 0x00683830

void EnSob1_FaceShopkeeper(EnSob1* self, PlayState* play); // 0x3B4ECC
void EnSob1_EndInteraction(PlayState* play, EnSob1* self); // 0x3DC29C

void EnSob1_PositionSelectedItem(EnSob1* self);                              // 0x3B57BC
void EnSob1_SetupStartShopping(PlayState* play, EnSob1* self, u8 skipHello); // 0x3DE088

#ifdef __cplusplus
}
#endif

#endif
