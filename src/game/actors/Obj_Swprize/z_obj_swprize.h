// A prize that appears when a switch is set. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Swprize/z_obj_swprize.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SWPRIZE_H
#define MM3D_Z_OBJ_SWPRIZE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJ_SWPRIZE_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

struct ObjSwprize;

typedef void (*ObjSwprizeActionFunc)(struct ObjSwprize*, PlayState*);

typedef struct ObjSwprize {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjSwprizeActionFunc actionFunc;
    /* 0x1FC */ s16 timer;
} ObjSwprize;

void ObjSwprize_DoNothing(ObjSwprize* self, PlayState* play); // 0x57A3D8
void func_80C253D0(ObjSwprize* self, PlayState* play);        // 0x3C28AC
void func_80C25654(ObjSwprize* self, PlayState* play);        // 0x581564
void func_80C256AC(ObjSwprize* self, PlayState* play);        // 0x3404D8
void func_80C2572C(ObjSwprize* self, PlayState* play);        // 0x340444

#ifdef __cplusplus
}
#endif

#endif
