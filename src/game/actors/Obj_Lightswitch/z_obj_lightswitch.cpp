/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Lightswitch/z_obj_lightswitch.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame counts: the
 * switch dims for 30 frames (mm's 20), ObjLightSwitch_Enabled waits for 15 hits (mm's 10) and 19 frames (mm's
 * 13), ObjLightswitch_Idle reacts to 15 hits (mm's 10), ObjLightswitch_PlayCinema holds the cutscene for 75 frames
 * (mm's 50), and ObjLightSwitch_Fade lowers the alpha by 133 a frame (mm's 200). CutsceneManager_IsNext and
 * CutsceneManager_Queue take MM3D's extra argument (0 and 1). ObjLightswitch_SetAction,
 * ObjLightswitch_UpdateSwitchFlags and ObjLightswitch_SpawnEffects are static because MM3D inlines them.
 * ObjLightswitch_SpawnEffects (in ObjLightSwitch_Fade, NON_MATCHING) keeps CLAMP_MAX(tempResult, 60.0f) - 30.0f in
 * tempResult and computes tempResultDiff from it in one expression (mm's `((x - 30.0f) + 30.0f) * Rand_ZeroOne()`
 * then `tempResult - 30.0f`), tests `tempResultDiff > 0.0f` (mm's `tempResult > 30.0f`), and adds the random term
 * to rand in a second statement; the sound is MM3D's NA_SE_EN_COMMON_EXTINCT_LEV. */
#include "game/actors/Obj_Lightswitch/z_obj_lightswitch.h"

extern "C" {

static void ObjLightswitch_UpdateSwitchFlags(ObjLightswitch* self, PlayState* play, s32 set) {
    Actor* thisx = &self->actor;

    if (set) {
        Flags_SetSwitch(play, LIGHTSWITCH_GET_SWITCH_FLAG(thisx));
    } else {
        Flags_UnsetSwitch(play, LIGHTSWITCH_GET_SWITCH_FLAG(thisx));
    }
}

#ifdef NON_MATCHING
static Color_RGBA8 sLightswitchEffectPrimColor = { 255, 255, 160, 160 };
static Color_RGBA8 sLightswitchEffectEnvColor = { 255, 0, 0, 0 };

static void ObjLightswitch_SpawnEffects(ObjLightswitch* self, PlayState* play) {
    Vec3f effectPos;
    f32 sinResult;
    f32 cosResult;
    f32 tempResult;
    f32 tempResultDiff;
    f32 rand;
    s32 alpha;

    sinResult = Math_SinS(self->actor.shape.rot.y);
    cosResult = Math_CosS(self->actor.shape.rot.y);
    alpha = self->colorAlpha;

    if (alpha >= (100 << 6)) {
        tempResult = (1.0f - (alpha * (1.0f / (255 << 6)))) * 400.0f;
        tempResult = CLAMP_MAX(tempResult, 60.0f) - 30.0f;
        tempResultDiff = Rand_ZeroOne() * (tempResult + 30.0f) - 30.0f;

        if (tempResultDiff > 0.0f) {
            tempResult = 30.0f;
        } else {
            tempResult = SQ(30.0f) - SQ(tempResultDiff);
            tempResult = CLAMP_MIN(tempResult, SQ(10.0f));
            tempResult = sqrtf(tempResult);
        }

        tempResult = 2.0f * ((Rand_ZeroOne() - 0.5f) * tempResult);
        rand = (30.0f - fabsf(tempResult)) * 0.5f;
        rand += Rand_ZeroOne() * 10.0f;

        effectPos.x = self->actor.world.pos.x + ((rand * sinResult) + (tempResult * cosResult));
        effectPos.y = self->actor.world.pos.y + tempResultDiff + 10.0f;
        effectPos.z = self->actor.world.pos.z + ((rand * cosResult) - (tempResult * sinResult));

        EffectSsDeadDb_Spawn(play, &effectPos, &gZeroVec3f, &gZeroVec3f, &sLightswitchEffectPrimColor,
                             &sLightswitchEffectEnvColor, 100, 0, 9);
    }
}
#endif

static void ObjLightswitch_SetAction(ObjLightswitch* self, ObjLightswitchSetupFunc setupFunc, u32 setState) {
    self->setupFunc = setupFunc;
    self->switchFlagSetType = setState;
    self->actionFunc = ObjLightswitch_PlayCinema;
}

void ObjLightswitch_PlayCinema(ObjLightswitch* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        ObjLightswitch_UpdateSwitchFlags(self, play, self->switchFlagSetType);
        self->cutsceneTimer = 75;
        self->setupFunc(self);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}

void ObjLightswitch_Idle(ObjLightswitch* self, PlayState* play) {
    s32 actorType = LIGHTSWITCH_GET_TYPE(&self->actor);

    if (self->hitState >= 15) {
        if (actorType == LIGHTSWITCH_TYPE_FAKE) {
            ObjLightswitch_SetAction(self, ObjLightSwitch_SetupFade, 1);
        } else {
            if (actorType == LIGHTSWITCH_TYPE_FLIP) {
                self->hitState = 0;
            }
            ObjLightswitch_SetAction(self, ObjLightSwitch_SetupAsleep, 1);
        }
    }
}

void ObjLightSwitch_SetupDisabled(ObjLightswitch* self) {
    self->colorShiftTimer = 30;
    self->faceState = LIGHTSWITCH_FACE_WAKING;
    self->actionFunc = ObjLightSwitch_Disabled;
}

void ObjLightSwitch_Enabled(ObjLightswitch* self, PlayState* play) {
    s32 actorType = LIGHTSWITCH_GET_TYPE(&self->actor);

    if (actorType == LIGHTSWITCH_TYPE_REGULAR) {
        // switch can be disabled outside of this actor by flag
        if (!Flags_GetSwitch(play, LIGHTSWITCH_GET_SWITCH_FLAG(&self->actor))) {
            ObjLightSwitch_SetupDisabled(self);
        }
    } else if (actorType == LIGHTSWITCH_TYPE_FLIP) {
        if (self->hitState >= 15) {
            self->hitState = 0;
            ObjLightswitch_SetAction(self, ObjLightSwitch_SetupDisabled, 0);
        }
    } else if (self->hitState == 0) {
        if (self->colorShiftTimer > 18) {
            ObjLightswitch_UpdateSwitchFlags(self, play, 0);
            ObjLightSwitch_SetupDisabled(self);
        } else {
            self->colorShiftTimer++;
        }
    } else {
        self->colorShiftTimer = 0;
    }
    self->edgeRot += self->edgeRotSpeed;
}

#ifdef NON_MATCHING
// 17 words off: sinResult, cosResult and the 30.0f constant are in s17-s19 in another order (s19, s18 and s17 in
// the game). The declaration order of the locals does not change it.
void ObjLightSwitch_Fade(ObjLightswitch* self, PlayState* play) {
    self->colorAlpha -= 133;
    ObjLightswitch_SpawnEffects(self, play); // spawn burning fire effect
    if (self->colorAlpha < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
}
#endif

void ObjLightSwitch_SetupAsleep(ObjLightswitch* self) {
    self->faceState = LIGHTSWITCH_FACE_ASLEEP;
    self->colorShiftTimer = 0;
    self->actionFunc = ObjLightSwitch_Asleep;
}

void ObjLightSwitch_SetupFade(ObjLightswitch* self) {
    self->colorAlpha = 255 << 6;
    self->actionFunc = ObjLightSwitch_Fade;
}
}
