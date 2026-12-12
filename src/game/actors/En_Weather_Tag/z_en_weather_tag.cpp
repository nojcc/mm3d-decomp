/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Weather_Tag/z_en_weather_tag.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's cutscene start, which
 * first stops the talk cutscene, as EnTimeTag_SoaringEngraving_StartCutscene does, starts with the player's cutscene,
 * and passes the second argument MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h);
 * EnWeatherTag_SetupAction is static here because MM3D inlines it. func_80966BF4 reads the day from gCommonData and the
 * light change from PlayState's own fields, where mm reads gSaveContext and play->envCtx. */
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

void func_80966BF4(EnWeatherTag* self, PlayState* play) {
    u8 changeLightNextConfig;
    CsCmdActorCue* cue;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_567)) {
        cue = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_567)];
        if ((play->csCtx.curFrame >= cue->startFrame) && (cue->id >= 2)) {
            switch (gCommonData.save.day) {
                case 0:
                case 1:
                default:
                    changeLightNextConfig = 0;
                    break;

                case 2:
                    changeLightNextConfig = 3;
                    break;

                case 3:
                    changeLightNextConfig = 4;
                    break;
            }

            Math_SmoothStepToF(&D_801F4E74, 0.0f, 0.2f, 0.02f, 0.001f);

            if (play->changeLightNextConfig != changeLightNextConfig) {
                play->changeLightEnabled = true;
                play->changeLightNextConfig = changeLightNextConfig;
                play->changeDuration = 100;
                play->changeLightTimer = play->changeDuration;
            }
        }
    }
}

#ifdef NON_MATCHING
// 6 off, same size. play stays in r5 and the player in r6; the game keeps play in r6 and the player in r5.
void func_809672DC(EnWeatherTag* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distance;
    f32 range;
    f32 strength = 0.0f;

    Actor_GetClosestPosOnPath(self->pathPoints, self->pathCount, &player->actor.world.pos, &self->actor.world.pos,
                              false);
    distance = Actor_WorldDistXZToActor(&player->actor, &self->actor);
    range = WEATHER_TAG_RANGE100(&self->actor);
    if (distance < range) {
        play->sandstormState = SANDSTORM_6;
        strength = 1.0f - (distance / range);
        if (0.8f < strength) {
            strength = 1.0f;
        }
        D_801F4E30 = 200.0f * strength;
    } else if (play->sandstormState == SANDSTORM_6) {
        D_801F4E30 = 0;
        play->sandstormState = SANDSTORM_7;
    }
    Math_SmoothStepToS(&play->adjFogNear, -40.0f * strength, 1, 1, 1);
}
#endif
}
