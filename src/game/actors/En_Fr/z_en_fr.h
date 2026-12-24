// The invisible spot that makes the camera drift slowly towards it while the player moves. From zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, src/overlays/actors/ovl_En_Fr/z_en_fr.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FR_H
#define MM3D_Z_EN_FR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnFr {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model; // MM3D's
} EnFr;                      // size = 0x1FC

void FUN_0052d218(Actor* thisx, PlayState* play); // 0x52D218, mm's EnFr_Destroy

#ifdef __cplusplus
}
#endif

#endif
