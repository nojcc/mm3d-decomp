/* armcc 5.04 b82 matched TU. */
/* Environment_ChangeLightSetting (0x21C2C0): changes the light setting, or keeps the current one to go back to. mm's
 * function of that name, written from the game's code. */
#include "global.h"

extern "C" {

void Environment_ChangeLightSetting(PlayState* play, u8 lightSetting) {
    if (play->lightMode == 0) {
        if (lightSetting == 31 || sKankyoData.unk_0D) {
            if (sKankyoData.unk_0A != 0xFF) {
                play->changeLightEnabled = true;
                play->changeLightNextConfig = sKankyoData.unk_0A;
                play->changeDuration = 20;
                play->changeLightTimer = play->changeDuration;
                sKankyoData.unk_0A = 0xFF;
            }
        } else if (play->changeLightNextConfig != lightSetting) {
            sKankyoData.unk_0A = play->lightConfig;
            play->changeLightEnabled = true;
            play->changeLightNextConfig = lightSetting;
            play->changeDuration = 20;
            play->changeLightTimer = play->changeDuration;
        }
    } else if (play->lightSetting != lightSetting && play->lightBlend >= 1.0f && play->lightSettingOverride == 0xFF) {
        if (lightSetting >= 31) {
            lightSetting = 0;
        }
        play->lightBlend = 0.0f;
        play->prevLightSetting = play->lightSetting;
        play->lightSetting = lightSetting;
    }
}
}
