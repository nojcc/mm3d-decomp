/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall/z_en_fall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: in
 * EnFall_StoppedOpenMouthMoon_PerformCutsceneActions the eye glow steps by 1 / 45.0f (mm's 1 / 30.0f, scaled to 30
 * frames a second), and a cue of 10 moves the moon with Cutscene_ActorTranslateAndYaw, then falls through into cue
 * 4's open-mouth draw (mm has no case 10). EnFall_MoonsTear_Fall drops mm's falling sound
 * (Actor_PlaySfx_Flagged) and passes Actor_Spawn MM3D's last argument; its inlined EnFall_MoonsTear_Initialize also
 * plays NA_SE_SY_MOONSTONE_FALL. */
#include "game/actors/En_Fall/z_en_fall.h"

extern "C" {

void EnFall_StoppedOpenMouthMoon_PerformCutsceneActions(EnFall* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_133)) {
        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133)]->id) {
            case 3:
                if (self->eyeGlowIntensity == 0.0f) {
                    Actor_PlaySfx(&self->actor, NA_SE_EV_MOON_EYE_FLASH);
                }
                self->eyeGlowIntensity += 1 / 45.0f;
                if (self->eyeGlowIntensity > 1.0f) {
                    self->eyeGlowIntensity = 1.0f;
                }
                break;

            case 10:
                Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133));
                // fallthrough
            case 4:
                self->actor.draw = EnFall_OpenMouthMoon_Draw;
                break;

            default:
                break;
        }
    }
}

void EnFall_Moon_PerformDefaultActions(EnFall* self, PlayState* play) {
    u16 currentDay;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_133)) {
        if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_133) &&
            play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133)]->id == 1) {
            self->actor.draw = NULL;
        } else {
            Actor_SetScale(&self->actor, self->scale * 3.6f);
            self->actor.draw = EnFall_Moon_Draw;
            if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_133) &&
                play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133)]->id == 2) {
                Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133));
            }
        }
    } else {
        if (self->actor.draw == NULL) {
            self->actor.draw = EnFall_Moon_Draw;
        }
        currentDay = CURRENT_DAY;
        if ((u16)self->currentDay != (u32)currentDay) {
            self->currentDay = currentDay;
            self->dayStartTime = CURRENT_TIME;
        }
        EnFall_Moon_AdjustScaleAndPosition(self, play);
    }
}

#ifdef NON_MATCHING
// 45 words off: the game keeps `this` in r4 and r5 for the inlined EnFall_MoonsTear_Initialize (a known blocker), and
// every register after it moves.
static void EnFall_MoonsTear_Initialize(EnFall* self) {
    s32 pad[2];

    self->actor.draw = EnFall_MoonsTear_Draw;
    if (self->actor.child != NULL) {
        // The focus of the child needs to be shifted in EnFall_Moon_Draw first,
        // otherwise the tear will spawn in the wrong place.
        Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.child->focus.pos);
    }
    self->actor.world.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.home.pos);
    self->actor.world.rot.x = Math_Vec3f_Pitch(&self->actor.world.pos, &self->actor.home.pos);
    self->actor.speed = Math_Vec3f_DistXYZ(&self->actor.world.pos, &self->actor.home.pos) / 82.0f;
    self->actor.shape.rot.x = self->actor.world.rot.x;
    self->actor.shape.rot.y = self->actor.world.rot.y;
    Audio_PlaySfx(NA_SE_SY_MOONSTONE_FALL);
}

void EnFall_MoonsTear_Fall(EnFall* self, PlayState* play) {
    s32 pad;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_517) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_517)]->id == 2) &&
        (self->actor.draw == NULL)) {
        EnFall_MoonsTear_Initialize(self);
    }

    if (self->actor.draw != NULL) {
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &self->actor.home.pos, self->actor.speed) <= 0.0f) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_GORON_BOUND_1);
            SET_WEEKEVENTREG(WEEKEVENTREG_74_80);
            SET_WEEKEVENTREG(WEEKEVENTREG_74_20);
            Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_TEST, self->actor.world.pos.x,
                               self->actor.world.pos.y, self->actor.world.pos.z, 0, 0, 0, -2);
            Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, self->actor.world.pos.x, self->actor.world.pos.y,
                        self->actor.world.pos.z, 0, 0, 0, CLEAR_TAG_PARAMS(CLEAR_TAG_LARGE_EXPLOSION), 1);
            self->actor.draw = NULL;
            self->actionFunc = FUN_00416d08;
        }
    }
}
#endif
}
