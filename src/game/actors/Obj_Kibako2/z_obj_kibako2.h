// A large wooden crate. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Kibako2/z_obj_kibako2.h, as far as ObjKibako2_Update reads it.
#ifndef MM3D_Z_OBJ_KIBAKO2_H
#define MM3D_Z_OBJ_KIBAKO2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjKibako2;

typedef void (*ObjKibako2ActionFunc)(struct ObjKibako2*, PlayState*);

typedef struct ObjKibako2 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x58];
    /* 0x264 */ ObjKibako2ActionFunc actionFunc;
    /* 0x268 */ u8 unk_1AC;
    /* 0x269 */ s8 skulltulaNoiseTimer;
} ObjKibako2;

void ObjKibako2_Update(Actor* thisx, PlayState* play); // 0x488500

#ifdef __cplusplus
}
#endif

#endif
