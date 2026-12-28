// A small object lying about, such as a sign. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z_en_a_keep.h,
// as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_A_OBJ_H
#define MM3D_Z_EN_A_OBJ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAObj;

typedef void (*EnAObjActionFunc)(struct EnAObj*, PlayState*);

typedef struct EnAObj {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnAObjActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder collision;
    /* 0x254 */ void* model; // MM3D's
} EnAObj;                    // size = 0x258

void FUN_003c9a6c(Actor* thisx, PlayState* play); // 0x3C9A6C, mm's EnAObj_Destroy
void FUN_0056d150(EnAObj* self, PlayState* play); // 0x56D150, as mm's EnAObj_Idle
void FUN_005681fc(EnAObj* self, PlayState* play); // 0x5681FC: FUN_0056d150's next action

#ifdef __cplusplus
}
#endif

#endif
