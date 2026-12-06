/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's cutscene start, which
 * first stops the talk cutscene, as EnTimeTag_SoaringEngraving_StartCutscene does, starts with the player's cutscene,
 * and passes the second argument MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h);
 * EnWeatherTag_SetupAction is static here because MM3D inlines it. */
#include "game/actors/En_Weather_Tag/z_en_weather_tag.h"

extern "C" {

static void EnWeatherTag_SetupAction(EnWeatherTag* self, EnWeatherTagActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void func_80967148(EnWeatherTag* self, PlayState* play) {
    s16 csId = self->actor.csId;

    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(csId, 1);
    } else if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, &self->actor);
        EnWeatherTag_SetupAction(self, EnWeatherTag_DoNothing);
    } else {
        CutsceneManager_Queue(csId, 1);
    }
}
}
