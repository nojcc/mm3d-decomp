// The moving Deku Flower platform. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Raillift/z_obj_raillift.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_RAILLIFT_H
#define MM3D_Z_OBJ_RAILLIFT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjRaillift;

typedef void (*ObjRailliftActionFunc)(struct ObjRaillift*, PlayState*);

#define OBJRAILLIFT_GET_TYPE(thisx) (((thisx)->params >> 0xF) & 1)
#define OBJRAILLIFT_HAS_FLAG(thisx) (((thisx)->params >> 0xD) & 1)
#define OBJRAILLIFT_GET_SWITCH_FLAG(thisx) ((thisx)->home.rot.x & 0x7F)
#define OBJRAILLIFT_GET_PATH_INDEX(thisx) ((thisx)->params & 0x7F)
#define OBJRAILLIFT_GET_STARTING_POINT(thisx) (((thisx)->params >> 7) & 0x1F)
#define OBJRAILLIFT_GET_SPEED(thisx) ((thisx)->home.rot.z * 0.1f)
#define OBJRAILLIFT_REACT_TO_PLAYER_ON_TOP(thisx) (((thisx)->params >> 0xE) & 1)

typedef enum {
    /* 0 */ OOT_WATER_TEMPLE_WATERFALL_PLATFORM,
    /* 1 */ DEKU_FLOWER_PLATFORM
} OBJRAILLIFT_TYPE;

#define ACTOR_OBJ_ETCETERA_MM3D 0x11B // MM3D's id of the Deku Flower that ObjRaillift_Init spawns
#define DEKU_FLOWER_PARAMS(type) (((type) << 7) & 0xFF80)
#define DEKU_FLOWER_TYPE_PINK 0

typedef struct ObjRaillift {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjRailliftActionFunc actionFunc;
    /* 0x210 */ f32 speed;
    /* 0x214 */ s32 endPoint;
    /* 0x218 */ s32 curPoint;
    /* 0x21C */ s32 direction; // +1 for forward, -1 for backward
    /* 0x220 */ Vec3s* pathPoints;
    /* 0x224 */ s32 isPlayerOnTop;
    /* 0x228 */ s32 isPlayerOnTopPrev;
    /* 0x22C */ f32 cycleSpeed;
    /* 0x230 */ f32 maxHeight;
    /* 0x234 */ s16 cycle;
    /* 0x236 */ s16 waitTimer;
    /* 0x238 */ s16 cutsceneTimer;
    /* 0x23C */ void* model; // MM3D's: func_003B9C2C's, Deku Flower platforms only
} ObjRaillift;

extern InitChainEntry sObjRailliftInitChain[]; // 0x0068BBF8, mm's sInitChain

void ObjRaillift_DoNothing(ObjRaillift* self, PlayState* play); // 0x284A54
void ObjRaillift_Move(ObjRaillift* self, PlayState* play);      // 0x58F364
void FUN_002d1ccc(ObjRaillift* self, PlayState* play); // mm's ObjRaillift_Teleport; byte-identical to FUN_002d1d1c
// MM3D's action for Deku Flower platforms with no switch to wait for; it switches to ObjRaillift_Move. Mm has none.
void FUN_00311314(ObjRaillift* self, PlayState* play);     // 0x311314
void FUN_004bf1ac(Actor* thisx, PlayState* play);          // 0x4BF1AC, mm's ObjRaillift_DrawDekuFlowerPlatform
void FUN_004bf1ec(Actor* thisx, PlayState* play);          // 0x4BF1EC, mm's ObjRaillift_DrawDekuFlowerPlatformColorful
void ObjRaillift_Init(Actor* thisx, PlayState* play);      // 0x467018
void ObjRaillift_Idle(ObjRaillift* self, PlayState* play); // 0x3448E0
void ObjRaillift_StartCutscene(ObjRaillift* self, PlayState* play); // 0x447930
void FUN_004a9ed0(Actor* thisx, PlayState* play);                   // 0x4A9ED0, mm's ObjRaillift_Update
void FUN_00467230(Actor* thisx, PlayState* play);                   // 0x467230, mm's ObjRaillift_Destroy

#ifdef __cplusplus
}
#endif

#endif
