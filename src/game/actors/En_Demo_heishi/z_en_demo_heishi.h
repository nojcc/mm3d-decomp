// The Clock Town gate soldier in the opening. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Demo_heishi/z_en_demo_heishi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DEMO_HEISHI_H
#define MM3D_Z_EN_DEMO_HEISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnDemoheishi {
    /* 0x000 */ Actor actor;
} EnDemoheishi;

void EnDemoheishi_SetupIdle(EnDemoheishi* self); // 0x309D74

#ifdef __cplusplus
}
#endif

#endif
