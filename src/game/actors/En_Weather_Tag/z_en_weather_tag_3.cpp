/* armcc 5.04 b82. func_80966B08 is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.c.
 * Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_8096689C and
 * EnWeatherTag_SetupAction are static because MM3D inlines them. func_80966A68 takes 3/2 of mm's step, halved (0x46CA74
 * to 0x46CAAC). func_80966D20 reads the weather mode through FUN_001b8398 (0x4913A8) and has no step of D_801F4E74.
 * func_80966E0C passes the current light config where mm passes 0 (0x3BDA28), and func_80966E84 and func_80966F74 the
 * day's (0x46D50C to 0x46D540, 0x46D470 to 0x46D4A4). The bytes at +0x883A and +0x883D of PlayState are where mm sets
 * its rain and snow (0x46D4D8, 0x46D56C, 0x3BDA5C); func_80966E0C sets 64 where mm sets 128 (0x3BDA58). FUN_003bd9b4
 * is mm's func_80966EF0: it passes the current light config (0x3BD9C0), sets the rain to 30, mm's 60 (0x3BDA00), and
 * calls FUN_001aef64 for mm's Environment_PlayStormNatureAmbience (0x3BD9FC). FUN_004af9b4 is an empty state
 * func_80966B08 ends in (0x3EA0EC). */
#include "game/actors/En_Weather_Tag/z_en_weather_tag.h"

extern "C" {

static void func_8096689C(EnWeatherTag* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distance;
    f32 partialResult;

    distance = Actor_WorldDistXZToActor(&player->actor, &self->actor);
    if (self->fadeDistance < distance) {
        distance = self->fadeDistance;
    }

    if (self->fadeDistance == 0) {
        self->fadeDistance = 1;
    }

    partialResult = 1.0f - (distance / self->fadeDistance);
    partialResult = (self->unk_208 / 32768.0f) * partialResult;

    play->windSpeed = (self->actor.world.rot.z * partialResult) + 30.0f;
    if (partialResult > 0.01f) {
        play->sandstormState = SANDSTORM_8;
        D_801F4E30 = 0x9B;
    } else if (play->sandstormState == SANDSTORM_8) {
        D_801F4E30 = 0;
        play->sandstormState = SANDSTORM_9;
    }
}

void func_80966A68(EnWeatherTag* self, PlayState* play) {
    self->unk_208 -= (s32)(self->unk_20C * 3.0f * 0.5f + 0.5f) >> 1;
    if (self->unk_208 == 0) {
        self->unk_208 = 1;
    }

    if ((s16)self->unk_208 < 0) {
        self->unk_208 = 0;
        Actor_Kill(&self->actor);
        EnWeatherTag_SetupAction(self, FUN_004c41e0);
    }

    func_8096689C(self, play);
}

#ifdef NON_MATCHING
// About 32 words off, two short. The game reaches the skybox bytes through a pointer to play + 0x86B0 (0x3EA044,
// 0x3EA04C), mm's play->envCtx; PlayState declares its fields one by one.
// Keeps the last value in the next byte, as FUN_0018ba88 does.
static void EnWeatherTag_SetSkybox(PlayState* play, u8 skybox) {
    play->unk_86C9[0] = play->unk_86C8;
    play->unk_86C8 = skybox;
}

void func_80966B08(EnWeatherTag* self, PlayState* play) {
    if (FUN_00444b50(self, play, 0, 0, play->lightConfig, 5, 100, WEATHER_MODE_2) || (FUN_001b8398() == 2)) {
        FUN_0017e63c(2);
        EnWeatherTag_SetSkybox(play, 2);
        if (play->sceneNum == SCENE_IKANAMAE) {
            EnWeatherTag_SetupAction(self, func_80966D20);
        } else {
            EnWeatherTag_SetupAction(self, FUN_004af9b4);
        }
    } else if (D_801F4E74 <= 0.01f) {
        FUN_0017e63c(CURRENT_DAY == 3 ? 6 : 0);
        EnWeatherTag_SetSkybox(play, 3);
    } else {
        Math_SmoothStepToF(&D_801F4E74, 0.0f, 0.2f, 0.02f, 0.001f);
    }
}
#endif

void func_80966D20(EnWeatherTag* self, PlayState* play) {
    u8 lightConfig;

    switch (gCommonData.save.day) {
        case 0:
        case 1:
        default:
            lightConfig = 0;
            break;

        case 2:
            lightConfig = 3;
            break;

        case 3:
            lightConfig = 4;
            break;
    }

    if (FUN_0046d2f8(self, play, 1, 0, 5, lightConfig, 100)) {
        EnWeatherTag_SetupAction(self, func_80966B08);
    }

    if (FUN_001b8398() != 2) {
        EnWeatherTag_SetupAction(self, func_80966B08);
    }
}

// The light config of the day.
static u8 EnWeatherTag_GetDayLightConfig(void) {
    switch (gCommonData.save.day) {
        case 0:
        case 1:
        default:
            return 0;

        case 2:
            return 3;

        case 3:
            return 4;
    }
}

void FUN_003bd9b4(EnWeatherTag* self, PlayState* play) {
    if (FUN_00444b50(self, play, 0, 1, play->lightConfig, 2, 100, WEATHER_MODE_4)) {
        FUN_001aef64(play);
        play->unk_883A = 30;
        EnWeatherTag_SetupAction(self, func_80966F74);
    }
}

void func_80966E0C(EnWeatherTag* self, PlayState* play) {
    if (FUN_00444b50(self, play, 0, 1, play->lightConfig, 2, 60, WEATHER_MODE_SNOW)) {
        play->unk_883D = 64;
        EnWeatherTag_SetupAction(self, func_80966E84);
    }
}

void func_80966E84(EnWeatherTag* self, PlayState* play) {
    if (FUN_0046d2f8(self, play, 1, 0, 2, EnWeatherTag_GetDayLightConfig(), 60)) {
        play->unk_883D = 0;
        EnWeatherTag_SetupAction(self, func_80966E0C);
    }
}

void func_80966F74(EnWeatherTag* self, PlayState* play) {
    if (FUN_0046d2f8(self, play, 1, 0, 2, EnWeatherTag_GetDayLightConfig(), 100)) {
        FUN_001736ac(play);
        play->unk_883A = 0;
        EnWeatherTag_SetupAction(self, FUN_003bd9b4);
    }
}

void FUN_004af9b4(EnWeatherTag* self, PlayState* play) {
}
}
