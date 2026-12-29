/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_kankyo.c.
 * Function bodies unchanged except that CURRENT_TIME and the timeSpeedOffset read drop mm's `(void)0,`, and that the
 * light colors are PlayState's own fields where mm reads play->envCtx; Environment_LerpRGB8 is static because MM3D
 * inlines it. MM3D's Environment_LerpAmbientColor also lerps PlayState's unk_8803, a color of its own, into
 * unk_87C6. Environment_NewDay reads sInitSkyboxConfig as byte +0x12 of this file's .data (sKankyoData, 0x688648);
 * skyboxConfig is at EnvironmentContext +0x1A and lightConfig at +0x55. The skybox clamp is `> SKYBOX_CONFIG_27`
 * (mm's `>= SKYBOX_CONFIG_MAX` encodes as cmp #28), and day 1 is its own switch case (mm groups it with the default);
 * both are the game's bytes. Environment_StopTime and Environment_StartTime set sEnvIsTimeStopped, byte +0xC of
 * sKankyoData. Environment_IsSceneUpsideDown (0x18DA5C) is mm's, reading PlayState's sceneNum,
 * with its ret flag returned as the comparison itself (mm's form loads the scene into r1 and presets r0).
 * Environment_DisableUnderwaterLights also passes false to Unk7CDB30's FUN_00191d3c (0x1723EC to 0x1723F8). */
#include "global.h"
#include "unk_7cdb30.h"

extern "C" {

f32 Environment_LerpWeight(u16 max, u16 min, u16 val) {
    f32 diff = max - min;

    if (diff != 0.0f) {
        f32 ret = 1.0f - (max - val) / diff;

        if (!(ret >= 1.0f)) {
            return ret;
        }
    }

    return 1.0f;
}

u16 Environment_GetTimeSpeed(PlayState* play) {
    u16 timeSpeed = 0;

    if (R_TIME_SPEED != 0) {
        timeSpeed = R_TIME_SPEED + (u16)gCommonData.save.timeSpeedOffset;
    }

    return timeSpeed;
}

u8 Environment_IsFinalHours(PlayState* play) {
    u8 ret = false;

    if ((gCommonData.save.day == 3) && (CURRENT_TIME < CLOCK_TIME(6, 0))) {
        ret = true;
    }

    return ret;
}

static void Environment_LerpRGB8(u8* from, Color_RGB8* to, f32 lerp, s16* dst) {
    Color_RGB8 result;

    Color_RGB8_Lerp((Color_RGB8*)from, to, lerp, &result);

    dst[0] = result.r - from[0];
    dst[1] = result.g - from[1];
    dst[2] = result.b - from[2];
}

void Environment_LerpAmbientColor(PlayState* play, Color_RGB8* to, f32 lerp) {
    Environment_LerpRGB8(play->ambientColor, to, lerp, play->adjAmbientColor);
    Environment_LerpRGB8(play->unk_8803, to, lerp, play->unk_87C6);
}

void Environment_LerpDiffuseColor(PlayState* play, Color_RGB8* to, f32 lerp) {
    Environment_LerpRGB8(play->light1Color, to, lerp, play->adjLight1Color);
    Environment_LerpRGB8(play->light2Color, to, lerp, play->adjLight2Color);
}

void Environment_NewDay(EnvironmentContext* envCtx) {
    u8 dayOffset = 0;

    if (gCommonData.save.day != 0) {
        dayOffset = gCommonData.save.day - 1;
    }

    envCtx->skyboxConfig = dayOffset + (sKankyoData.initSkyboxConfig * 3);
    envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;

    if (sKankyoData.initSkyboxConfig == SKYBOX_CONFIG_4) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_14;
        envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;
    } else if (sKankyoData.initSkyboxConfig == SKYBOX_CONFIG_5) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_16;
        envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;
    } else if (sKankyoData.initSkyboxConfig == SKYBOX_CONFIG_6) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_17;
        envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;
    } else if (sKankyoData.initSkyboxConfig == SKYBOX_CONFIG_7) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_18 + dayOffset;
        envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;
    } else if (sKankyoData.initSkyboxConfig == SKYBOX_CONFIG_8) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_21 + dayOffset;
        envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;
    } else if (sKankyoData.initSkyboxConfig == SKYBOX_CONFIG_9) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_24;
        envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;
    } else if (sKankyoData.initSkyboxConfig == SKYBOX_CONFIG_10) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_25 + dayOffset;
        envCtx->changeSkyboxNextConfig = envCtx->skyboxConfig;
    }

    if (dayOffset >= 3) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_13;
        envCtx->changeSkyboxNextConfig = SKYBOX_CONFIG_13;
    }

    if (envCtx->skyboxConfig > SKYBOX_CONFIG_27) {
        envCtx->skyboxConfig = SKYBOX_CONFIG_0;
        envCtx->changeSkyboxNextConfig = SKYBOX_CONFIG_0;
    }

    switch (gCommonData.save.day) {
        case 1:
            envCtx->lightConfig = 0;
            envCtx->changeLightNextConfig = 0;
            break;

        case 2:
            envCtx->lightConfig = 3;
            envCtx->changeLightNextConfig = 3;
            break;

        case 3:
            envCtx->lightConfig = 4;
            envCtx->changeLightNextConfig = 4;
            break;

        default:
            envCtx->lightConfig = 0;
            envCtx->changeLightNextConfig = 0;
            break;
    }
}

void Environment_StopTime(void) {
    sKankyoData.isTimeStopped = true;
}

void Environment_StartTime(void) {
    sKankyoData.isTimeStopped = false;
}

s32 Environment_IsSceneUpsideDown(PlayState* play) {
    return (play->sceneNum == SCENE_F41) || (play->sceneNum == SCENE_INISIE_R);
}

void Environment_DisableUnderwaterLights(PlayState* play) {
    if (play->lightMode == LIGHT_MODE_TIME) {
        if (sKankyoData.unk_0B) {
            sKankyoData.unk_0B = false;
            play->lightConfig = sKankyoData.lightConfigAfterUnderwater;
            play->changeLightNextConfig = sKankyoData.lightConfigAfterUnderwater;
        }
    } else if (sKankyoData.unk_0B) {
        sKankyoData.unk_0B = false;
        play->lightSetting = sKankyoData.lightConfigAfterUnderwater;
        play->lightBlendEnabled = false;
        play->lightSettingOverride = LIGHT_SETTING_OVERRIDE_NONE;
        play->lightBlend = 1.0f;
    }

    Unk7CDB30::Get().FUN_00191d3c(false);
}
}
