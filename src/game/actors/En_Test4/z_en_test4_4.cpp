/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test4/z_en_test4.c.
 * FUN_004046d8 (0x4046D8) is mm's EnTest4_Update. MM3D's: each weather is updated only if D_00685A50 is set, not by the
 * storm's state (0x404728 to 0x404730, 0x404758 to 0x404760). FUN_004a5900 and FUN_00190560 are where mm has
 * EnTest4_UpdateWeatherClear and EnTest4_UpdateWeatherRainy (0x404738, 0x404768), and the actor's weather is set here
 * when FUN_001b8398 returns the other one (0x404744 to 0x404784). The number of stars is worked out twice (0x404794,
 * 0x4047A0), where mm keeps it in numStars. EnTest4_SetSkyboxNumStars is static: MM3D inlines it (0x404788 to
 * 0x4047B4). */
#include "game/actors/En_Test4/z_en_test4.h"

extern "C" {

static void EnTest4_SetSkyboxNumStars(EnTest4* self, PlayState* play) {
    if (THREEDAY_GET_SKYBOX_NUM_STARS(&self->actor) > 0) {
        DAT_00688666 = THREEDAY_GET_SKYBOX_NUM_STARS(&self->actor);
    }
}

void FUN_004046d8(Actor* thisx, PlayState* play) {
    EnTest4* self = (EnTest4*)thisx;
    Player* player = GET_PLAYER(play);

    if (player->stateFlags1 & PLAYER_STATE1_2) {
        return;
    }

    self->actionFunc(self, play);

    switch (self->weather) {
        case THREEDAY_WEATHER_CLEAR:
            if (D_00685A50) {
                FUN_004a5900(play);
                if (FUN_001b8398() == WEATHER_MODE_RAIN) {
                    self->weather = THREEDAY_WEATHER_RAIN;
                }
            }
            break;

        case THREEDAY_WEATHER_RAIN:
            if (D_00685A50) {
                FUN_00190560(play);
                if (FUN_001b8398() == WEATHER_MODE_CLEAR) {
                    self->weather = THREEDAY_WEATHER_CLEAR;
                }
            }
            break;

        default:
            break;
    }

    EnTest4_SetSkyboxNumStars(self, play);
}
}
