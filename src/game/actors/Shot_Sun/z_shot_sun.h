// The Sun’s Song and Song of Storms fairy spawners. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Shot_Sun/z_shot_sun.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_SHOT_SUN_H
#define MM3D_Z_SHOT_SUN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SHOTSUN_GET_TYPE(thisx) ((thisx)->params & 0xFF)
#define SHOTSUN_FAIRY_SPAWNER_SUNS 0x40
#define SHOTSUN_FAIRY_SPAWNER_STORMS 0x41

struct ShotSun;

typedef void (*ShotSunActionFunc)(struct ShotSun*, PlayState*);

typedef struct ShotSun {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ ShotSunActionFunc actionFunc;
    /* 0x254 */ Vec3s hitboxPos;
    /* 0x25A */ s16 timer;
} ShotSun;

void ShotSun_TriggerFairy(ShotSun* self, PlayState* play);   // 0x345028
void ShotSun_SpawnFairy(ShotSun* self, PlayState* play);     // 0x2AAFAC
void ShotSun_UpdateHyliaSun(ShotSun* self, PlayState* play); // 0x58B574

#ifdef __cplusplus
}
#endif

#endif
