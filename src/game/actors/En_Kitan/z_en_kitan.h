// The Keaton. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Kitan/z_en_kitan.h, as far
// as EnKitan_TalkAfterGivingPrize reads it.
#ifndef MM3D_Z_EN_KITAN_H
#define MM3D_Z_EN_KITAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKitan;

typedef void (*EnKitanActionFunc)(struct EnKitan*, PlayState*);

typedef struct EnKitan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ ColliderCylinder collider;
    /* 0xAFC */ char unk_AFC[0x6];
    /* 0xB02 */ s16 timer;
    /* 0xB04 */ EnKitanActionFunc actionFunc;
} EnKitan;

void EnKitan_WaitToAppear(EnKitan* self, PlayState* play);              // 0x284E7C
void FUN_003fdf34(Actor* thisx, PlayState* play);                       // 0x3FDF34, set as the draw function
void EnKitan_Appear(EnKitan* self, PlayState* play);                    // 0x2D12F0
void EnKitan_WaitForPlayer(EnKitan* self, PlayState* play);             // 0x58ADB0
void EnKitan_Update(EnKitan* self, PlayState* play);                    // 0x3FDF68
void EnKitan_TalkAfterGivingPrize(EnKitan* self, PlayState* play);      // 0x5231DC
void EnKitan_WaitForPrizeTextboxClosed(EnKitan* self, PlayState* play); // 0x285608
void EnKitan_Talk(EnKitan* self, PlayState* play);                      // 0x585B3C
void EnKitan_Leave(EnKitan* self, PlayState* play);                     // 0x25B0A0

#ifdef __cplusplus
}
#endif

#endif
