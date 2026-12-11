/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.c:
 * func_80967060. Its own static EnWeatherTag_SetupAction, so z_en_weather_tag.cpp's copy stays inlined into
 * func_80967148. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. The picture spot is
 * the same (1055, -145, 181). The on-screen test is x in [65, 335) and y in [-15, 255) (mm: 70 and 30
 * inside the screen). It stores the next action at unk_1F8, and that action is FUN_004d2cf0: mm's
 * func_80967148, which this project already uses for the copy at 0x36C7C0. */
#include "game/actors/En_Weather_Tag/z_en_weather_tag.h"

extern "C" {

void FUN_004d2cf0(EnWeatherTag* self, PlayState* play); // 0x4D2CF0, mm's func_80967148

static void EnWeatherTag_SetupAction(EnWeatherTag* self, EnWeatherTagActionFunc actionFunc) {
    self->unk_1F8 = actionFunc;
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
            EnWeatherTag_SetupAction(self, FUN_004d2cf0);
        }
    }
}
}
