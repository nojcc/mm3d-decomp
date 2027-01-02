// Environment (z_kankyo.cpp). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64environment.h, as far as
// it is used. MM3D's skyboxConfig is at +0x1A (mm: +0x17) and lightConfig at +0x55 (mm: +0x1F).
#ifndef MM3D_Z3DENVIRONMENT_H
#define MM3D_Z3DENVIRONMENT_H

#include "types.h"
#include "z3Dmath.h"

// mm's WeatherMode, as far as it is used.
#define WEATHER_MODE_CLEAR 0
#define WEATHER_MODE_RAIN 1
#define WEATHER_MODE_2 2
#define WEATHER_MODE_SNOW 3
#define WEATHER_MODE_4 4

#define LIGHT_MODE_TIME 0
#define LIGHT_SETTING_OVERRIDE_NONE 0xFF
#define LIGHT_BLEND_OVERRIDE_NONE 0

typedef enum SkyboxConfig {
    /* 0x00 */ SKYBOX_CONFIG_0,
    /* 0x01 */ SKYBOX_CONFIG_1,
    /* 0x02 */ SKYBOX_CONFIG_2,
    /* 0x03 */ SKYBOX_CONFIG_3,
    /* 0x04 */ SKYBOX_CONFIG_4,
    /* 0x05 */ SKYBOX_CONFIG_5,
    /* 0x06 */ SKYBOX_CONFIG_6,
    /* 0x07 */ SKYBOX_CONFIG_7,
    /* 0x08 */ SKYBOX_CONFIG_8,
    /* 0x09 */ SKYBOX_CONFIG_9,
    /* 0x0A */ SKYBOX_CONFIG_10,
    /* 0x0B */ SKYBOX_CONFIG_11,
    /* 0x0C */ SKYBOX_CONFIG_12,
    /* 0x0D */ SKYBOX_CONFIG_13,
    /* 0x0E */ SKYBOX_CONFIG_14,
    /* 0x0F */ SKYBOX_CONFIG_15,
    /* 0x10 */ SKYBOX_CONFIG_16,
    /* 0x11 */ SKYBOX_CONFIG_17,
    /* 0x12 */ SKYBOX_CONFIG_18,
    /* 0x13 */ SKYBOX_CONFIG_19,
    /* 0x14 */ SKYBOX_CONFIG_20,
    /* 0x15 */ SKYBOX_CONFIG_21,
    /* 0x16 */ SKYBOX_CONFIG_22,
    /* 0x17 */ SKYBOX_CONFIG_23,
    /* 0x18 */ SKYBOX_CONFIG_24,
    /* 0x19 */ SKYBOX_CONFIG_25,
    /* 0x1A */ SKYBOX_CONFIG_26,
    /* 0x1B */ SKYBOX_CONFIG_27,
    /* 0x1C */ SKYBOX_CONFIG_MAX
} SkyboxConfig;

// One of the scene's light settings, MM3D's, as far as FUN_00246398 reads it; the colors lie as in PlayState's current
// settings (play + 0x8800).
typedef struct EnvLightSettings {
    /* 0x00 */ u8 ambientColor[3];
    /* 0x03 */ u8 unk_03[3];
    /* 0x06 */ char unk_06[0x3];
    /* 0x09 */ u8 light1Color[3];
    /* 0x0C */ char unk_0C[0x3];
    /* 0x0F */ u8 light2Color[3];
    /* 0x12 */ u8 fogColor[3];
    /* 0x15 */ char unk_15[0xB];
} EnvLightSettings; // size = 0x20

typedef struct EnvironmentContext {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ u8 unk_18; // FUN_0018ba88 sets it to 1, keeping the last value in unk_19
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 skyboxConfig;
    /* 0x1B */ u8 changeSkyboxNextConfig;
    /* 0x1C */ char unk_1C[0x39];
    /* 0x55 */ u8 lightConfig;
    /* 0x56 */ u8 changeLightNextConfig;
    /* 0x57 */ char unk_57[0xB5];
    /* 0x10C */ f32 unk_10C; // FUN_0018bee4 steps it with Math_SmoothStepToF
    /* 0x110 */ char unk_110[0x38];
    /* 0x148 */ EnvLightSettings* lightSettingsList; // mm's envCtx.lightSettingsList
} EnvironmentContext;

// z_kankyo's .data. sInitSkyboxConfig is the byte at +0x12; sTimeJump is the u16 at +0x14.
typedef struct {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u8 unk_02;                     // FUN_0017e63c sets it and FUN_001b8398 returns it
    /* 0x03 */ u8 lightConfigAfterUnderwater; // mm's gLightConfigAfterUnderwater
    /* 0x04 */ char unk_04[0x6];
    /* 0x0A */ u8 unk_0A;        // the light setting to go back to, 0xFF none (Environment_ChangeLightSetting)
    /* 0x0B */ s8 unk_0B;        // mm's D_801F4F31
    /* 0x0C */ s8 isTimeStopped; // mm's sEnvIsTimeStopped, a u8 there
    /* 0x0D */ u8 unk_0D;        // Environment_ChangeLightSetting goes back to unk_0A while it is set
    /* 0x0E */ u8 unk_0E;        // FUN_0018ba88 clears it
    /* 0x0F */ char unk_0F[0x3];
    /* 0x12 */ u8 initSkyboxConfig;
} KankyoStaticData;

#ifdef __cplusplus
extern "C" {
#endif

extern KankyoStaticData sKankyoData; // 0x688648
// Two of its bytes under mm's names: FUN_0046d2f8 reaches each by its own address (0x46D444, 0x46D450).
extern u8 gLightConfigAfterUnderwater; // 0x68864B
extern u8 gInterruptSongOfStorms;      // 0x68864C

#define SKYBOX_NORMAL_SKY 1 // PlayState.skyboxId; mm's

extern s32 D_0068866C; // 0x0068866C
void FUN_0018bee4(struct PlayState* play, EnvironmentContext* envCtx, struct View* view, struct PlayUnk100* gfxCtx,
                  Vec3f* pos, f32 scale, f32 colorIntensity, f32 arg7, f32 arg8, s16 glareStrength, u8 isSun,
                  f32* arg11, s32* arg12, s32 arg13, s32 arg14); // 0x18BEE4
// 0x46485C: starts the change to the sky of a weather, over duration frames
void FUN_0046485c(EnvironmentContext* envCtx, u8 weatherMode, u16 duration);
void Environment_DrawSunLensFlare(struct PlayState* play, EnvironmentContext* envCtx, struct View* view,
                                  struct PlayUnk100* gfxCtx, Vec3f* vec); // 0x16FBF0
#ifdef __cplusplus
}
#endif

// mm's gLightningStrike.
typedef struct LightningStrike {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 flashRed;
    /* 0x02 */ u8 flashGreen;
    /* 0x03 */ u8 flashBlue;
    /* 0x04 */ u8 flashAlphaTarget;
    /* 0x08 */ f32 delayTimer;
} LightningStrike; // size = 0xC

extern "C" LightningStrike D_0079C6E0; // 0x79C6E0

#endif
