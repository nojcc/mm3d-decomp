// The Skull Kid in cutscenes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Stk/z_dm_stk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_STK_H
#define MM3D_Z_DM_STK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmStk;

typedef void (*DmStkActionFunc)(struct DmStk*, PlayState*);

typedef struct DmStk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA54];
    /* 0xC4C */ DmStkActionFunc actionFunc;
} DmStk;

void DmStk_ClockTower_StartDropOcarinaCutscene(DmStk* self, PlayState* play);        // 0x4457F8
void DmStk_ClockTower_WaitForDropOcarinaCutsceneToEnd(DmStk* self, PlayState* play); // 0x46E3C8
void DmStk_ClockTower_Idle(DmStk* self, PlayState* play);                            // 0x3BE310
void DmStk_StartTelescopeCutscene(DmStk* self, PlayState* play);                     // 0x381660
void DmStk_DoNothing(DmStk* self, PlayState* play);                                  // 0x2AC1B0

#ifdef __cplusplus
}
#endif

#endif
