// Tingle, floating on his balloon and selling maps. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bal/z_en_bal.h, as far as the functions in this directory read it. mm's PictoActor is the
// actor here; MM3D's actionFunc sits 0xBE0 bytes after mm's and purchaseMapId 0xA64 bytes after mm's.
#ifndef MM3D_Z_EN_BAL_H
#define MM3D_Z_EN_BAL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// The map Tingle sells; from zeldaret/mm's include/z64scene.h.
typedef enum TingleMapId {
    /* 0 */ TINGLE_MAP_CLOCK_TOWN,
    /* 1 */ TINGLE_MAP_WOODFALL,
    /* 2 */ TINGLE_MAP_SNOWHEAD,
    /* 3 */ TINGLE_MAP_ROMANI_RANCH,
    /* 4 */ TINGLE_MAP_GREAT_BAY,
    /* 5 */ TINGLE_MAP_STONE_TOWER
} TingleMapId;

#define TINGLE_ANIM_TWIST 4

#define WEEKEVENTREG_TINGLE_MAP_BOUGHT_CLOCK_TOWN PACK_WEEKEVENTREG_FLAG(35, 0x01)
#define WEEKEVENTREG_TINGLE_MAP_BOUGHT_WOODFALL PACK_WEEKEVENTREG_FLAG(35, 0x02)
#define WEEKEVENTREG_TINGLE_MAP_BOUGHT_SNOWHEAD PACK_WEEKEVENTREG_FLAG(35, 0x04)
#define WEEKEVENTREG_TINGLE_MAP_BOUGHT_ROMANI_RANCH PACK_WEEKEVENTREG_FLAG(35, 0x08)
#define WEEKEVENTREG_TINGLE_MAP_BOUGHT_GREAT_BAY PACK_WEEKEVENTREG_FLAG(35, 0x10)
#define WEEKEVENTREG_TINGLE_MAP_BOUGHT_STONE_TOWER PACK_WEEKEVENTREG_FLAG(35, 0x20)

struct EnBal;

typedef void (*EnBalActionFunc)(struct EnBal*, PlayState*);

typedef struct EnBal {
    /* 0x000 */ Actor actor; // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xAE4];
    /* 0xD6C */ EnBalActionFunc actionFunc;
    /* 0xD70 */ char unk_D70[0x7C];
    /* 0xDEC */ s32 eyeTexIndex;
    /* 0xDF0 */ char unk_DF0[0xE];
    /* 0xDFE */ s16 forceEyesShut;
    /* 0xE00 */ char unk_E00[0x4];
    /* 0xE04 */ s16 textId;
    /* 0xE06 */ char unk_E06[0x6];
    /* 0xE0C */ s16 timer;
    /* 0xE0E */ char unk_E0E[0x2];
    /* 0xE10 */ s16 purchaseMapId;
    /* 0xE12 */ char unk_E12[0x5];
    /* 0xE17 */ u8 unk_E17; // MM3D's
} EnBal;

extern struct AnimationInfo D_00670A74[]; // mm's sAnimationInfo

void EnBal_OfferGetItem(EnBal* self, PlayState* play); // 0x31BB78
void FUN_002da988(EnBal* self, PlayState* play);       // 0x2DA988: mm's EnBal_Talk, probably
void EnBal_ThankYou(EnBal* self, PlayState* play);     // 0x3F5FE0
void FUN_003f628c(EnBal* self);                        // 0x3F628C: mm's EnBal_SetupTalk, probably
void FUN_005483d0(s16 tingleIndex);                    // 0x5483D0: where mm calls Inventory_SetWorldMapCloudVisibility
void FUN_0059b390(struct Unk59B390* self);             // 0x59B390

#ifdef __cplusplus
}
#endif

#endif
