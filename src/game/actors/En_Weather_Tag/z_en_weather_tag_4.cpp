/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.c.
 * FUN_0046d2f8 (0x46D2F8) is func_80966758. `this` is `self`. MM3D's: the change takes 3/2 of the frames, rounded
 * (0x46D390 to 0x46D3D8); where mm sets gWeatherMode to WEATHER_MODE_CLEAR, FUN_0017e63c gets the day's weather, after
 * the two timers are set (0x46D3DC to 0x46D408); and FUN_0046485c starts the sky's change over the same frames
 * (0x46D414 to 0x46D428). */
#include "game/actors/En_Weather_Tag/z_en_weather_tag.h"

extern "C" {

u8 FUN_0046d2f8(EnWeatherTag* self, PlayState* play, s32 a3, s32 a4, u8 lightConfig, u8 changeLightNextConfig,
                u16 changeDuration) {
    Player* player = GET_PLAYER(play);
    u8 returnVal = 0;

    if (WEATHER_TAG_RANGE100(&self->actor) < Actor_WorldDistXZToActor(&player->actor, &self->actor)) {
        if (play->lightConfig == play->changeLightNextConfig) {
            gInterruptSongOfStorms = true;
            if (!(play->lightMode == LIGHT_MODE_TIME) || ((play->lightConfig != 1) && !play->changeLightEnabled)) {
                gInterruptSongOfStorms = false;
                play->changeLightEnabled = true;
                play->lightConfig = lightConfig;
                play->changeLightNextConfig = changeLightNextConfig;
                gLightConfigAfterUnderwater = changeLightNextConfig;
                play->changeDuration = (s32)(changeDuration * 3.0f / 2.0f + 0.5f);
                play->changeLightTimer = play->changeDuration;
                FUN_0017e63c(CURRENT_DAY == 3 ? 6 : 0);
                FUN_0046485c((EnvironmentContext*)play->unk_86B0, FUN_001b8398(), play->changeDuration);
                returnVal = 1;
            }
        }
    }
    return returnVal;
}
}
