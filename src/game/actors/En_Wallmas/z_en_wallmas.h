// Wallmaster. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WALLMAS_H
#define MM3D_Z_EN_WALLMAS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnWallmas {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x650];
    /* 0x848 */ f32 detectionRadius;
} EnWallmas;

void EnWallmas_TimerInit(EnWallmas* self, PlayState* play); // 0x30BE94

#ifdef __cplusplus
}
#endif

#endif
