/* armcc 5.04 b82 matched TU. */
/* FUN_00246398 (0x246398): blends one of the scene's light settings toward another, writing over the first: the ambient
 * color, the three bytes after it, both light colors and the fog color. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00246398(EnvironmentContext* envCtx, s32 lightSetting, s32 toSetting, f32 lerp) {
    EnvLightSettings* to = &envCtx->lightSettingsList[toSetting];
    EnvLightSettings* settings = &envCtx->lightSettingsList[lightSetting];
    s32 i;

    for (i = 0; i < 3; i++) {
        settings->ambientColor[i] = F32_LERPIMP(settings->ambientColor[i], to->ambientColor[i], lerp);
        settings->unk_03[i] = F32_LERPIMP(settings->unk_03[i], to->unk_03[i], lerp);
        settings->light1Color[i] = F32_LERPIMP(settings->light1Color[i], to->light1Color[i], lerp);
        settings->light2Color[i] = F32_LERPIMP(settings->light2Color[i], to->light2Color[i], lerp);
        settings->fogColor[i] = F32_LERPIMP(settings->fogColor[i], to->fogColor[i], lerp);
    }
}
}
