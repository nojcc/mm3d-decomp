// The song staff shown on a wall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gakufu/z_en_gakufu.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GAKUFU_H
#define MM3D_Z_EN_GAKUFU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGakufu;

typedef void (*EnGakufuActionFunc)(struct EnGakufu*, PlayState*);

typedef struct EnGakufu {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s32 songIndex;
    /* 0x1FC */ u8 buttonIndex[8];
    /* 0x204 */ EnGakufuActionFunc actionFunc;
    /* 0x208 */ void* models[8]; // freed by the destroy function
} EnGakufu;                      // size = 0x228

void EnGakufu_ProcessNotes(EnGakufu* self);                        // 0x2D3868
void EnGakufu_DisplayOnTimer(EnGakufu* self, PlayState* play);     // 0x2AC540
void FUN_00426240(Actor* thisx, PlayState* play);                  // 0x426240, mm's EnGakufu_Update
void EnGakufu_PlayRewardCutscene(EnGakufu* self, PlayState* play); // 0x259E18
void FUN_00580ac8(EnGakufu* self, PlayState* play);                // 0x580AC8, where mm sets EnGakufu_DoNothing

#ifdef __cplusplus
}
#endif

#endif
