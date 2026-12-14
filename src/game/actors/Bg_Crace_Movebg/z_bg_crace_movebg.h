// The moving doors of the Deku Shrine's race. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Crace_Movebg/z_bg_crace_movebg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_CRACE_MOVEBG_H
#define MM3D_Z_BG_CRACE_MOVEBG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BG_CRACE_MOVEBG_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define BG_CRACE_MOVEBG_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 4) & 0x7F)
#define BG_CRACE_MOVEBG_GET_CLOSE_WAIT_TIMER(thisx) (((thisx)->params >> 0xB) & 0x1F)

struct BgCraceMovebg;

typedef void (*BgCraceMovebgActionFunc)(struct BgCraceMovebg*, PlayState*);

typedef struct BgCraceMovebg {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgCraceMovebgActionFunc actionFunc;
    /* 0x210 */ f32 doorHeight;
    /* 0x214 */ f32 targetDoorHeight;
    /* 0x218 */ char unk_218[0x4];
    /* 0x21C */ f32 openSpeed;
    /* 0x220 */ s32 stateFlags;
    /* 0x224 */ s32 closeWaitTimer;
    /* 0x228 */ char unk_228[0x1C];
    /* 0x244 */ void* model;
} BgCraceMovebg;

#define BG_CRACE_MOVEBG_TYPE_CLOSING 0
#define BG_CRACE_MOVEBG_TYPE_OPENING 1
#define BG_CRACE_MOVEBG_TYPE_UNUSED_CLOSING 2

#define BG_CRACE_MOVEBG_FLAG_BUTLER_IS_BEYOND_DOOR (1 << 0)
#define BG_CRACE_MOVEBG_FLAG_PLAYER_IS_BEYOND_DOOR (1 << 1)
#define BG_CRACE_MOVEBG_FLAG_ALREADY_LOADED (1 << 3)

void BgCraceMovebg_Destroy(Actor* thisx, PlayState* play);                                      // 0x4B1A88
void BgCraceMovebg_OpeningDoor_Open(BgCraceMovebg* self, PlayState* play);                      // 0x2523C8
void BgCraceMovebg_OpeningDoor_DoNothing(BgCraceMovebg* self, PlayState* play);                 // 0x56489C
void BgCraceMovebg_ClosingDoor_CheckIfPlayerIsBeyondDoor(BgCraceMovebg* self, PlayState* play); // 0x4DED60
void BgCraceMovebg_ClosingDoor_DoNothing(BgCraceMovebg* self, PlayState* play);                 // 0x24F668
void BgCraceMovebg_ClosingDoor_WaitToClose(BgCraceMovebg* self, PlayState* play);               // 0x37B2BC

#ifdef __cplusplus
}
#endif

#endif
