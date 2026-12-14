// The clock tower's doors. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Tokei_Tobira/z_obj_tokei_tobira.h, as far as ObjTokeiTobira_StartCutscene reads it.
#ifndef MM3D_Z_OBJ_TOKEI_TOBIRA_H
#define MM3D_Z_OBJ_TOKEI_TOBIRA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjTokeiTobira;

typedef void (*ObjTokeiTobiraActionFunc)(struct ObjTokeiTobira*, PlayState*);

typedef struct ObjTokeiTobira {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjTokeiTobiraActionFunc actionFunc;
} ObjTokeiTobira;

void ObjTokeiTobira_StartCutscene(ObjTokeiTobira* self); // 0x46B768

#ifdef __cplusplus
}
#endif

#endif
