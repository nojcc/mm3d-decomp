// A sound source that follows a path (rivers, waves, crowds). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_River_Sound/z_en_river_sound.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RIVER_SOUND_H
#define MM3D_Z_EN_RIVER_SOUND_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRiverSound;

#define RS_RIVER_DEFAULT_LOW_FREQ 0xFD

typedef struct EnRiverSound {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 playSound; // unused remnant of OoT (mm)
    /* 0x1F9 */ u8 soundFreqIndex;
    /* 0x1FA */ u8 numPoints;
    /* 0x1FC */ Vec3s* pathPoints;
} EnRiverSound;

void EnRiverSound_Update(Actor* thisx, PlayState* play); // 0x4CCC30

#ifdef __cplusplus
}
#endif

#endif
