// The aliens' night cutscene actors (aliens, Romani, cows, UFO). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Invadepoh_Demo/z_en_invadepoh_demo.h, as far as it is used.
#ifndef MM3D_Z_EN_INVADEPOH_DEMO_H
#define MM3D_Z_EN_INVADEPOH_DEMO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnInvadepohDemo;

typedef void (*EnInvadepohDemoActionFunc)(struct EnInvadepohDemo*, PlayState*);

typedef enum EnInvadepohDemoCowCueId {
    /* 0 */ EN_INVADEPOH_DEMO_COW_CUEID_DO_NOTHING,
    /* 1 */ EN_INVADEPOH_DEMO_COW_CUEID_IDLE,
    /* 2 */ EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_1,
    /* 3 */ EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_2,
    /* 4 */ EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_3,
    /* 5 */ EN_INVADEPOH_DEMO_COW_CUEID_MAX
} EnInvadepohDemoCowCueId;

typedef struct EnInvadepohDemo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnInvadepohDemoActionFunc actionFunc;
    /* 0x1FC */ s32 type;
    /* 0x200 */ f32 speed;
    /* 0x204 */ s32 cueChannel;
    /* 0x208 */ s32 cueId;
    /* 0x20C */ s32 pathIndex;
    /* 0x210 */ s32 pointIndex;
} EnInvadepohDemo; // size = 0x214 (at least)

void EnInvadepohDemo_Cow_UpdateCommon(EnInvadepohDemo* self, PlayState* play); // 0x248398
void EnInvadepohDemo_Cow_FollowPath(EnInvadepohDemo* self, PlayState* play);   // 0x531054

#ifdef __cplusplus
}
#endif

#endif
