// A dog of the Doggy Racetrack's race. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Racedog/z_en_racedog.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RACEDOG_H
#define MM3D_Z_EN_RACEDOG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnRacedog {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5E4];
    /* 0x7DC */ s32 currentPoint;
} EnRacedog;

#ifdef __cplusplus
}
#endif

#endif
