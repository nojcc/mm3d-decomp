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

#define WEATHER_TAG_RANGE100(thisx) ((u8)(((thisx)->params >> 8) & 0xFF) * 100.0f)

#define SANDSTORM_6 6
#define SANDSTORM_7 7

typedef struct EnWeatherTag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnWeatherTagActionFunc unk_1F8; // func_80967060's next action
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ u8 pathCount;
    /* 0x201 */ char unk_201[0x3];
    /* 0x204 */ Vec3s* pathPoints;
    /* 0x208 */ char unk_208[0x2FC];
    /* 0x504 */ EnWeatherTagActionFunc actionFunc;
} EnWeatherTag;

void EnWeatherTag_DoNothing(EnWeatherTag* self, PlayState* play); // 0x51C2D4
void func_80967148(EnWeatherTag* self, PlayState* play);          // 0x36C7C0
void func_809672DC(EnWeatherTag* self, PlayState* play);          // 0x3EA144

extern f32 D_801F4E74; // 0x006886A4, mm's, which func_80966BF4 steps toward 0
extern u8 D_801F4E30;  // 0x00688659, mm's, which func_809672DC stores as a byte

#ifdef __cplusplus
}
#endif

#endif
