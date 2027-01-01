// The Curiosity Shop man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fsn/z_en_fsn.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FSN_H
#define MM3D_Z_EN_FSN_H

#include "global.h"
#include "game/actors/En_GirlA/z_en_girla.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFsn;

typedef void (*EnFsnActionFunc)(struct EnFsn*, PlayState*);

typedef enum EnFsnCutsceneState {
    /* 0 */ ENFSN_CUTSCENESTATE_STOPPED,
    /* 1 */ ENFSN_CUTSCENESTATE_WAITING,
    /* 2 */ ENFSN_CUTSCENESTATE_PLAYING
} EnFsnCutsceneState;

// MM3D's offsets; mm's fields from cutsceneState on sit 0x710 further on.
typedef struct EnFsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnFsnActionFunc actionFunc;
    /* 0x2E0 */ EnFsnActionFunc prevActionFunc; // Used to return to correct browsing function
    /* 0x2E4 */ char unk_2E4[0x9C];
    /* 0x380 */ Vec3s headRot;
    /* 0x386 */ char unk_386[0x4E6];
    /* 0x86C */ s32 unk_86C;
    /* 0x870 */ char unk_870[0x208];
    /* 0xA78 */ s16 cutsceneState;
    /* 0xA7A */ s16 csId;
    /* 0xA7C */ s16 lookToShopkeeperCsId;
    /* 0xA7E */ s16 lookToShelfCsId;
    /* 0xA80 */ s16 lookToShopkeeperFromShelfCsId;
    /* 0xA82 */ s16 lookToShopkeeperBuyingCsId;
    /* 0xA84 */ s16 price;
    /* 0xA86 */ u16 textId; // mm's name; FUN_00355fc0 clears it once the talk is accepted
    /* 0xA88 */ u8 isSelling;
    /* 0xA89 */ u8 cursorIndex;
    /* 0xA8A */ char unk_A8A[0x2];
    /* 0xA8C */ s32 getItemId;
    /* 0xA90 */ char unk_A90[0xC];
    /* 0xA9C */ s16 numSellingItems;
    /* 0xA9E */ char unk_A9E[0x2];
    /* 0xAA0 */ EnGirlA* items[3];
    /* 0xAAC */ char unk_AAC[0x2D];
    /* 0xAD9 */ u8 drawCursor;
    /* 0xADA */ char unk_ADA[0x2];
    /* 0xADC */ StickDirectionPrompt stickLeftPrompt;
    /* 0xB14 */ StickDirectionPrompt stickRightPrompt;
    /* 0xB4C */ char unk_B4C[0x10];
    /* 0xB5C */ s16 animIndex;
    /* 0xB5E */ u16 flags;
} EnFsn;

#define ENFSN_END_CONVERSATION (1 << 0)
#define ENFSN_GIVE_ITEM (1 << 1)
#define ENFSN_GAVE_KEATONS_MASK (1 << 2)
#define ENFSN_GAVE_LETTER_TO_MAMA (1 << 3)
#define ENFSN_OFFER_FINAL_PRICE (1 << 6)
#define ENFSN_HAGGLE (1 << 7)
#define ENFSN_ANGRY (1 << 8)
#define ENFSN_CALM_DOWN (1 << 9)

// mm's FsnAnimation, as far as it is used
#define FSN_ANIM_HANDS_ON_COUNTER_LOOP 5
#define FSN_ANIM_SLAM_COUNTER_LOOP 11
#define FSN_ANIM_MAKE_OFFER 12

void EnFsn_UpdateCursorPos(EnFsn* self, PlayState* play); // 0x3DA870
void EnFsn_BrowseShelf(EnFsn* self, PlayState* play);     // 0x4256EC
void EnFsn_LookToShelf(EnFsn* self, PlayState* play);     // 0x355D88
void EnFsn_StartBuying(EnFsn* self, PlayState* play);     // 0x2DD104
void FUN_002dcf8c(EnFsn* self, PlayState* play);          // 0x2DCF8C, where mm sets EnFsn_DeterminePrice
void FUN_003ce5cc(EnFsn* self, PlayState* play);          // 0x3CE5CC, where mm sets EnFsn_SetupDeterminePrice

void FUN_002dd480(EnFsn* self, PlayState* play); // 0x2DD480
void FUN_002dd584(EnFsn* self, PlayState* play); // 0x2DD584, mm's EnFsn_Haggle

#ifdef __cplusplus
}
#endif

#endif
