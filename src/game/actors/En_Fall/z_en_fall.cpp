/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall/z_en_fall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: in
 * EnFall_StoppedOpenMouthMoon_PerformCutsceneActions the eye glow steps by 1 / 45.0f (mm's 1 / 30.0f, scaled to 30
 * frames a second), and a cue of 10 moves the moon with Cutscene_ActorTranslateAndYaw, then falls through into cue
 * 4's open-mouth draw (mm has no case 10). EnFall_MoonsTear_Fall drops mm's falling sound
 * (Actor_PlaySfx_Flagged) and passes Actor_Spawn MM3D's last argument; its inlined EnFall_MoonsTear_Initialize also
 * plays NA_SE_SY_MOONSTONE_FALL. EnFall_RisingDebris_InitializeEffect (NON_MATCHING): MM3D has 25 debris effects of
 * 0x28 bytes (mm's 50 of 0x24). EnFall_StoppedClosedMouthMoon_PerformCutsceneActions (NON_MATCHING) also hides the
 * moon on cue 10, plays its three cutscene sounds with Audio_PlaySfx_2 (mm's Actor_PlaySfx) and scales its frames by
 * 3/2 (1590, 1633, 1954 and 1718; 841, 885, 1105 and 975).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * FUN_003ce5c4 is mm's EnFall_Update, in the update slot of the profile at 0x675944 (named FUN_: other functions
 * share its code shape). */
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

#ifdef NON_MATCHING
// EnFall_StoppedClosedMouthMoon_PerformCutsceneActions: 2 words off; the game stores the NULL draw from r1, armcc from
// r0.
void EnFall_StoppedClosedMouthMoon_PerformCutsceneActions(EnFall* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_133)) {
        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133)]->id) {
            case 2:
                Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133));
                break;

            case 4:
            case 10:
                self->actor.draw = NULL;
                break;

            default:
                break;
        }
    }

    if ((play->sceneNum == SCENE_OKUJOU) && (gCommonData.sceneLayer == 2)) {
        switch (play->csCtx.scriptIndex) {
            case 0:
                switch (play->csCtx.curFrame) {
                    case 1590:
                        Audio_PlaySfx_2(NA_SE_EN_MOON_SCREAM1);
                        break;

                    case 1633:
                        Audio_PlaySfx_2(NA_SE_EV_MOON_CRY);
                        break;

                    case 1954:
                        Audio_PlaySfx_2(NA_SE_EV_SLIP_MOON);
                        break;

                    default:
                        break;
                }
                if (play->csCtx.curFrame >= 1718) {
                    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_FALL_POWER);
                }
                break;

            case 1:
                switch (play->csCtx.curFrame) {
                    case 841:
                        Audio_PlaySfx_2(NA_SE_EN_MOON_SCREAM1);
                        break;

                    case 885:
                        Audio_PlaySfx_2(NA_SE_EV_MOON_CRY);
                        break;

                    case 1105:
                        Audio_PlaySfx_2(NA_SE_EV_SLIP_MOON);
                        break;

                    default:
                        break;
                }
                if (play->csCtx.curFrame >= 975) {
                    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_FALL_POWER);
                }
                break;

            default:
                break;
        }
    }
}

#endif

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

#ifdef NON_MATCHING
// 22 words off: in case 3 the game copies `this` to r0 for the world.pos.y store (mov r0, r4), which swaps s1 and s2
// and adds a word. MM3D reads dayStartTime before the clock and compares it reversed (both chosen because they match).
void EnFall_Moon_AdjustScaleAndPosition(EnFall* self, PlayState* play) {
    u16 dayStartTime = self->dayStartTime;
    u16 currentTime = CURRENT_TIME;
    f32 finalDayRelativeHeight;

    if (dayStartTime > currentTime) {
        finalDayRelativeHeight = 1.0f - (((f32)dayStartTime - (f32)currentTime) * (1.0f / 0x10000));
    } else {
        finalDayRelativeHeight = ((f32)currentTime - (f32)dayStartTime) * (1.0f / 0x10000);
    }
    switch (CURRENT_DAY) {
        case 0:
            Actor_SetScale(&self->actor, self->scale * 1.2f);
            CopyF32(&self->actor.world.pos.y, &self->actor.home.pos.y);
            break;

        case 1:
            Actor_SetScale(&self->actor, self->scale * 2.4f);
            CopyF32(&self->actor.world.pos.y, &self->actor.home.pos.y);
            break;

        case 2:
            Actor_SetScale(&self->actor, self->scale * 3.6f);
            CopyF32(&self->actor.world.pos.y, &self->actor.home.pos.y);
            break;

        case 3:
            Actor_SetScale(&self->actor, self->scale * 3.6f);
            if (EN_FALL_TYPE(&self->actor) == EN_FALL_TYPE_LODMOON_INVERTED_STONE_TOWER) {
                self->actor.world.pos.y =
                    self->actor.home.pos.y + (finalDayRelativeHeight * 6700.0f * (self->scale * 6.25f));
            } else {
                self->actor.world.pos.y =
                    self->actor.home.pos.y - (finalDayRelativeHeight * 6700.0f * (self->scale * 6.25f));
            }
            break;

        default:
            break;
    }
}
#endif

#ifdef NON_MATCHING
// 34 words off: the game gives play, zero, the cue type and the actor's +0x100 base r5 to r8 in another order, and in
// case 2 reloads fireballAlpha after the += 3. MM3D drops mm's skybox turn and EnFall_Fireball_SetPerVertexAlpha
// calls, and its steps are scaled for 30 fps (0.01f * 2 / 3, +3, -1; mm: 0.01f, +4, -2).
void EnFall_Fireball_Update(Actor* thisx, PlayState* play) {
    EnFall* self = (EnFall*)thisx;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_450)) {
        self->actor.draw = EnFall_Fireball_Draw;
        if (self->flags & FLAG_FIRE_BALL_INTENSIFIES) {
            self->fireballIntensity += 0.01f * 2.0f / 3.0f;
            if (self->fireballIntensity > 1.0f) {
                self->fireballIntensity = 1.0f;
            }
        }
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, 450));

        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, 450)]->id) {
            default:
                self->actor.draw = NULL;
                self->fireballAlpha = 0;
                break;

            case 2:
                if (self->fireballAlpha < 100) {
                    self->fireballAlpha += 3;
                }
                if (self->fireballAlpha > 100) {
                    self->fireballAlpha = 100;
                }
                break;

            case 3:
                if (self->fireballAlpha > 0) {
                    self->fireballAlpha -= 1;
                }
                if (self->fireballAlpha < 0) {
                    self->fireballAlpha = 0;
                }
                break;

            case 4:
                self->flags |= FLAG_FIRE_BALL_INTENSIFIES;
                break;

            case 5:
                break;
        }
    } else {
        self->actor.draw = NULL;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_450) && (self->fireballAlpha > 0)) {
        Audio_PlaySfx_2(NA_SE_EV_MOON_FALL_LAST);
    }
    Actor_SetScale(&self->actor, self->scale * 1.74f);
}
#endif

#ifdef NON_MATCHING
// 35 words off: armcc swaps the registers of self and debrisEffects (r5 and r6) and of two VFP temporaries; with
// plain float copies (which the game's ldr/str rules out) it is 25 off.
s32 EnFall_RisingDebris_InitializeEffect(EnFall* self) {
    s16 angle;
    s32 i;
    f32 scale;

    for (i = 0; i < ARRAY_COUNT(debrisEffects); i++) {
        if (debrisEffects[i].modelIndex >= 3) {
            debrisEffects[i].modelIndex = (s32)Rand_ZeroFloat(3.0f);
            CopyF32(&debrisEffects[i].pos.x, &self->actor.world.pos.x);
            CopyF32(&debrisEffects[i].pos.y, &self->actor.world.pos.y);
            CopyF32(&debrisEffects[i].pos.z, &self->actor.world.pos.z);
            angle = Rand_CenteredFloat(0x10000);
            scale = (1.0f - (Rand_ZeroFloat(1.0f) * Rand_ZeroFloat(1.0f))) * 3000.0f;
            debrisEffects[i].pos.x += Math_SinS(angle) * scale;
            debrisEffects[i].pos.z += Math_CosS(angle) * scale;
            debrisEffects[i].velocity.x = 0.0f;
            debrisEffects[i].velocity.z = 0.0f;
            debrisEffects[i].velocity.y = 80.0f;
            debrisEffects[i].rot.x = Rand_CenteredFloat(0x10000);
            debrisEffects[i].rot.y = Rand_CenteredFloat(0x10000);
            debrisEffects[i].rot.z = Rand_CenteredFloat(0x10000);
            self->activeDebrisEffectCount++;
            return true;
        }
    }

    return false;
}
#endif

void FUN_003ce5c4(Actor* thisx, PlayState* play) {
    EnFall* self = (EnFall*)thisx;

    self->actionFunc(self, play);
}
}
