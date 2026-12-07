// The spawner of the pushable block that moves along a path by switch flags. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_Obj_Makeoshihiki/z_obj_makeoshihiki.h.
#ifndef MM3D_Z_OBJ_MAKEOSHIHIKI_H
#define MM3D_Z_OBJ_MAKEOSHIHIKI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJMAKEOSHIHIKI_GET_PATH_INDEX(thisx) (((thisx)->params >> 7) & 0x7F)
#define OBJMAKEOSHIHIKI_GET_SWITCH_FLAG_1(thisx) ((thisx)->home.rot.z & 0x7F)
#define OBJMAKEOSHIHIKI_GET_SWITCH_FLAG_2(thisx) ((thisx)->params & 0x7F)

typedef struct ObjMakeoshihiki {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Vec3s* pathPoints;
    /* 0x1FC */ s32 pathCount;
} ObjMakeoshihiki;

void ObjMakeoshihiki_Init(Actor* thisx, PlayState* play);   // 0x4CED94
void ObjMakeoshihiki_Update(Actor* thisx, PlayState* play); // 0x4E5E0C

#ifdef __cplusplus
}
#endif

#endif
