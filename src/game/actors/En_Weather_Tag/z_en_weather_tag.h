// A tag that changes the weather. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WEATHER_TAG_H
#define MM3D_Z_EN_WEATHER_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWeatherTag;

typedef void (*EnWeatherTagActionFunc)(struct EnWeatherTag*, PlayState*);

typedef struct EnWeatherTag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x30C];
    /* 0x504 */ EnWeatherTagActionFunc actionFunc;
} EnWeatherTag;

void EnWeatherTag_DoNothing(EnWeatherTag* self, PlayState* play); // 0x51C2D4

extern f32 D_801F4E74; // 0x006886A4, mm's, which func_80966BF4 steps toward 0

#ifdef __cplusplus
}
#endif

#endif
