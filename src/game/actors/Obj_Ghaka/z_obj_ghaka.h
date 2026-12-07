// Darmani's grave. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Obj_Ghaka/z_obj_ghaka.h,
// as far as it is used.
#ifndef MM3D_Z_OBJ_GHAKA_H
#define MM3D_Z_OBJ_GHAKA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjGhaka;

typedef void (*ObjGhakaActionFunc)(struct ObjGhaka*, PlayState*);

typedef struct ObjGhaka {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjGhakaActionFunc actionFunc;
} ObjGhaka;

void func_80B3C39C(ObjGhaka* self, PlayState* play); // 0x2EAB70
void func_80B3C4E0(ObjGhaka* self, PlayState* play); // 0x2EAA88
void func_80B3C624(ObjGhaka* self, PlayState* play); // 0x32DAC8
void func_80B3C260(ObjGhaka* self);                  // 0x4095FC

#ifdef __cplusplus
}
#endif

#endif
