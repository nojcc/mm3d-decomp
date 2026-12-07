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

typedef void (*EnOssanActionFunc)(struct EnOssan*, PlayState*);
typedef void (*EnOssanBlinkFunc)(struct EnOssan*);

typedef struct EnOssan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x27C];
    /* 0x474 */ EnOssanActionFunc actionFunc;
    /* 0x478 */ EnOssanActionFunc prevActionFunc; // Used to restore back to correct browsing function
    /* 0x47C */ char unk_47C[0x5A];
    /* 0x4D6 */ s8 objectSlot;
    /* 0x4D7 */ char unk_4D7[0x9];
    /* 0x4E0 */ EnGirlA* items[8];
    /* 0x500 */ char unk_500[0x2E];
    /* 0x52E */ u8 cursorIndex;
    /* 0x52F */ char unk_52F[0x81];
    /* 0x5B0 */ s16 lookToShopkeeperCsId;
    /* 0x5B2 */ s16 lookToLeftShelfCsId;
    /* 0x5B4 */ s16 lookToRightShelfCsId;
    /* 0x5B6 */ s16 lookToShopKeeperFromShelfCsId;
    /* 0x5B8 */ s16 csId;
    /* 0x5BA */ s16 cutsceneState;
    /* 0x5BC */ char unk_5BC[0x632];
    /* 0xBEE */ s16 blinkTimer;
    /* 0xBF0 */ EnOssanBlinkFunc blinkFunc;
} EnOssan;

void EnOssan_Blink(EnOssan* self);                             // 0x29A8C0
void EnOssan_InitShop(EnOssan* self, PlayState* play);         // 0x246720
void EnOssan_ContinueShopping(EnOssan* self, PlayState* play); // 0x468540
void EnOssan_UpdateCursorPos(PlayState* play, EnOssan* self);  // 0x43A360
void EnOssan_BrowseLeftShelf(EnOssan* self, PlayState* play);  // 0x3DC338
void EnOssan_BrowseRightShelf(EnOssan* self, PlayState* play); // 0x40C20C
void FUN_002eb468(EnOssan* self, PlayState* play);             // 0x2EB468
void FUN_0032eb84(EnOssan* self, PlayState* play);             // 0x32EB84
void EnOssan_StartShopping(PlayState* play, EnOssan* self);    // 0x3B6BA0

#define ENOSSAN_CUTSCENESTATE_STOPPED 0
#define ENOSSAN_CUTSCENESTATE_WAITING 1
#define ENOSSAN_CUTSCENESTATE_PLAYING 2

#define ENOSSAN_CURIOSITY_SHOP_MAN 0
#define ENOSSAN_PART_TIME_WORKER 1

extern s16 sEnOssanObjectIds[];            // 0x0067F844, mm's sObjectIds
extern InitChainEntry sEnOssanInitChain[]; // 0x0067F848, mm's sInitChain

#ifdef __cplusplus
}
#endif

#endif
