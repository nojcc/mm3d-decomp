// The Deku Scrub Playground's rupee elevator. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Lupygamelift/z_obj_lupygamelift.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_LUPYGAMELIFT_H
#define MM3D_Z_OBJ_LUPYGAMELIFT_H

#include "global.h"
#include "game/actors/En_Gamelupy/z_en_gamelupy.h"
#include "game/actors/Obj_Raillift/z_obj_raillift.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjLupygamelift;

typedef void (*ObjLupygameliftActionFunc)(struct ObjLupygamelift*, PlayState*);

#define OBJLUPYGAMELIFT_GET_PATH_INDEX(thisx) ((thisx)->params & 0x7F)
#define OBJLUPYGAMELIFT_GET_START_POINT(thisx) (((thisx)->params >> 7) & 0x1F)
#define OBJLUPYGAMELIFT_GET_RUPEE_COLOR(thisx) (((thisx)->params >> 0xC) & 1)

typedef struct ObjLupygamelift {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjLupygameliftActionFunc actionFunc;
    /* 0x210 */ f32 targetSpeedXZ;
    /* 0x214 */ s32 pointCount;
    /* 0x218 */ s32 pointIndex;
    /* 0x21C */ Vec3s* pathPoints;
    /* 0x220 */ s16 timer;
    /* 0x224 */ void* model; // MM3D's: func_003B9C2C's
} ObjLupygamelift;

extern InitChainEntry sObjLupygameliftInitChain[]; // 0x0068B66C, mm's sInitChain

void ObjLupygamelift_Init(Actor* thisx, PlayState* play);          // 0x4CEB80
void FUN_004ced6c(Actor* thisx, PlayState* play);                  // 0x4CED6C, mm's ObjLupygamelift_Destroy
void ObjLupygamelift_Wait(ObjLupygamelift* self, PlayState* play); // 0x4F6EC0
void ObjLupygamelift_Move(ObjLupygamelift* self, PlayState* play); // 0x4DCA40

#ifdef __cplusplus
}
#endif

#endif
