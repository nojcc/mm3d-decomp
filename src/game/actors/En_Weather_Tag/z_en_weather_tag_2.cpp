/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.c:
 * func_80967060, func_80967148 and EnWeatherTag_DoNothing. Bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d; EnWeatherTag_SetupAction is static because MM3D inlines it. The picture spot is mm's (1055, -145,
 * 181). The on-screen test is x in [65, 335) and y in [-15, 255) (mm: 70 and 30 inside the screen). func_80967148
 * passes the second argument MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). */
#include "game/actors/En_Weather_Tag/z_en_weather_tag.h"

extern "C" {

static void EnWeatherTag_SetupAction(EnWeatherTag* self, EnWeatherTagActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void func_80967060(EnWeatherTag* self, PlayState* play) {
    Vec3f worldPos;
    Vec3f screenPos;

    worldPos.x = 1055.0f;
    worldPos.y = -145.0f;
    worldPos.z = 181.0f;

    Play_GetScreenPos(play, &worldPos, &screenPos);

    if (play->view.fovy < 25.0f) {
        if ((screenPos.x >= 65.0f) && (screenPos.x < (SCREEN_WIDTH - 65.0f)) && (screenPos.y >= -15.0f) &&
            (screenPos.y < 255.0f)) {
            EnWeatherTag_SetupAction(self, func_80967148);
        }
    }
}

void func_80967148(EnWeatherTag* self, PlayState* play) {
    s8 csId = self->actor.csId;

    if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_Start(csId, &self->actor);
        EnWeatherTag_SetupAction(self, EnWeatherTag_DoNothing);
    } else {
        CutsceneManager_Queue(csId, 1);
    }
}

void EnWeatherTag_DoNothing(EnWeatherTag* self, PlayState* play) {
}
}
