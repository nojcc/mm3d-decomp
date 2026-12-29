// A tag that changes the weather. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WEATHER_TAG_H
#define MM3D_Z_EN_WEATHER_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// mm's WeatherMode, as far as it is used.
#define WEATHER_MODE_2 2
#define WEATHER_MODE_SNOW 3
#define WEATHER_MODE_4 4

struct EnWeatherTag;

typedef void (*EnWeatherTagActionFunc)(struct EnWeatherTag*, PlayState*);

#define WEATHER_TAG_RANGE100(thisx) ((u8)(((thisx)->params >> 8) & 0xFF) * 100.0f)

#define SANDSTORM_6 6
#define SANDSTORM_7 7
#define SANDSTORM_8 8
#define SANDSTORM_9 9

typedef struct EnWeatherTag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnWeatherTagActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ u8 pathCount;
    /* 0x201 */ char unk_201[0x3];
    /* 0x204 */ Vec3s* pathPoints;
    /* 0x208 */ u16 unk_208;      // mm's unk154
    /* 0x20A */ u16 fadeDistance; // mm's name
    /* 0x20C */ u16 unk_20C;      // mm's unk158
    /* 0x20E */ char unk_20E[0x2];
} EnWeatherTag; // size = 0x210

void EnWeatherTag_DoNothing(EnWeatherTag* self, PlayState* play); // 0x4D2D3C
void func_80967148(EnWeatherTag* self, PlayState* play);          // 0x4D2CF0
void func_809672DC(EnWeatherTag* self, PlayState* play);          // 0x3EA144
void func_80966A68(EnWeatherTag* self, PlayState* play);          // 0x46CA68
void func_80966B08(EnWeatherTag* self, PlayState* play);          // 0x3EA008
void func_80966D20(EnWeatherTag* self, PlayState* play);          // 0x491340
void func_80966E0C(EnWeatherTag* self, PlayState* play);          // 0x3BDA1C
void func_80966E84(EnWeatherTag* self, PlayState* play);          // 0x46D4F8
void func_80966F74(EnWeatherTag* self, PlayState* play);          // 0x46D45C
void FUN_003bd9b4(EnWeatherTag* self, PlayState* play);           // 0x3BD9B4, mm's func_80966EF0
void FUN_004af9b4(EnWeatherTag* self, PlayState* play);           // 0x4AF9B4, an empty state
void FUN_004c41e0(EnWeatherTag* self, PlayState* play);           // 0x4C41E0, mm's EnWeatherTag_Die

// 0x46D2F8, mm's func_80966758
u8 FUN_0046d2f8(EnWeatherTag* self, PlayState* play, s32 a3, s32 a4, u8 lightConfig, u8 changeLightNextConfig,
                u16 changeDuration);

extern f32 D_801F4E74; // 0x006886A4, mm's, which func_80966BF4 steps toward 0
extern u8 D_801F4E30;  // 0x00688659, mm's, which func_809672DC stores as a byte

static inline void EnWeatherTag_SetupAction(EnWeatherTag* self, EnWeatherTagActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

#ifdef __cplusplus
}
#endif

#endif
