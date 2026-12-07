// The Lost Woods ground and trees of the opening cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Opstage/z_dm_opstage.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_OPSTAGE_H
#define MM3D_Z_DM_OPSTAGE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DmOpstage {
    /* 0x000 */ DynaPolyActor dyna;
} DmOpstage;

#define DMOPSTAGE_GET_TYPE(thisx) ((thisx)->params & 0xFF)
#define DMOPSTAGE_GET_CUE_TYPE_OFFSET(thisx) (((thisx)->params >> 8) & 0xFF)

typedef enum DmOpstageType {
    /* 0 */ DMOPSTAGE_TYPE_GROUND
} DmOpstageType;

#ifdef __cplusplus
}
#endif

#endif
