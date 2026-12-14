/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.c.
 * FUN_004d2cf0 is mm's func_80967148. Its own unit: z_en_weather_tag.cpp already has that name for a different
 * body, and z_en_weather_tag_2.cpp's static setup stays there. `this` is `self`. The cutscene id is the actor's
 * signed byte. IsNext takes 0, Start is not the player cutscene, Queue takes 1, and the next action is the empty
 * function at 0x4D2D3C, stored at unk_1F8. */
#include "game/actors/En_Weather_Tag/z_en_weather_tag.h"

extern "C" {

void FUN_004d2d3c(EnWeatherTag* self, PlayState* play) {
}

void FUN_004d2cf0(EnWeatherTag* self, PlayState* play) {
    s8 csId = self->actor.csId;

    if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_Start(csId, &self->actor);
        self->unk_1F8 = FUN_004d2d3c;
    } else {
        CutsceneManager_Queue(csId, 1);
    }
}
}
