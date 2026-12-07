// The blue warp. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Door_Warp1/z_door_warp1.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DOOR_WARP1_H
#define MM3D_Z_DOOR_WARP1_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DoorWarp1 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x198];
    /* 0x3A4 */ u8 unk_202; // mm's name, after its offset there
} DoorWarp1;

#define DOORWARP1_GET_FF(thisx) ((thisx)->params & 0xFF)
#define DOORWARP1_GET_FF00_1(thisx) (((thisx)->params >> 8) & 0xFF)
#define DOORWARP1_GET_FF00_3(thisx) ((thisx)->params >> 8)

#define ENDOORWARP1_FF_6 6

#ifdef __cplusplus
}
#endif

#endif
