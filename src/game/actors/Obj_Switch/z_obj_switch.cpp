/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Switch/z_obj_switch.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and DynaPolyActor_IsPlayerOnTop
 * as FUN_004ec7dc; ObjSwitch_SetFloorSwitchSnapPlayerState and ObjSwitch_TryPlayCutsceneInit are static because
 * MM3D inlines them.
 * Grezzo's: ObjSwitch_TryPlayCutscene and each of ObjSwitch_FloorSwitchUp's cases also need Link's health
 * (gCommonData.save.health) nonzero; ObjSwitch_FloorSwitchDown first disables the switch's collision while unk_322
 * is set (FUN_004d66a0, mm's DynaPoly_DisableCollision), and sets its release timer with a conditional expression;
 * its release timers are 1.5 times mm's for 30 fps (3 and 9). CutsceneManager_IsNext and CutsceneManager_Queue take
 * MM3D's second argument. ObjSwitch_FloorSwitchPushDownInit and ObjSwitch_FloorSwitchRiseUpInit are inlined but also
 * stored as setupFunc, so they stay external.
 * Also the switches' movement and the eye and crystal switches' steps. ObjSwitch_StopCutscene takes the actor
 * (`&self->dyna.actor`) and casts it, as mm's Actor* functions do, where mm's takes ObjSwitch*;
 * ObjSwitch_CrystalUpdateTimer, ObjSwitch_PlayFootSwitchSfx, ObjSwitch_PlayDiamondSwitchSfx,
 * ObjSwitch_FloorSwitchDownInit, ObjSwitch_EyeSwitchClosedInit, ObjSwitch_CrystalSwitchOnInit and
 * ObjSwitch_LargeFloorSwitchDownInit are static because MM3D inlines them. Grezzo's: the crystal switches' disable
 * timer is 15 (mm's 10) and the floor switches' release timer 9 (mm's 6), both scaled for 30 frames a second;
 * ObjSwitch_CrystalSwitchOnInit and ObjSwitch_CrystalSwitchOffInit only set actionFunc (mm's also set the color);
 * ObjSwitch_FloorSwitchPushDown and ObjSwitch_LargeFloorSwitchPushDown make no Rumble_Request;
 * ObjSwitch_FloorSwitchDownInit sets the scale before the timer and actionFunc (mm's last). NA_SE_EV_FOOT_SWITCH and
 * NA_SE_EV_DIAMOND_SWITCH are MM3D's ids. ObjSwitch_FloorSwitchUpInit and ObjSwitch_FloorSwitchDownInit copy
 * floorSwitchUpScale and floorSwitchDownScale to the scale with CopyF32.
 * FUN_004b00f0 and FUN_004b0100 (mm's ObjSwitch_CrystalSwitchTurnOnInit and ObjSwitch_CrystalSwitchTurnOffInit) only
 * set actionFunc; named FUN_ because the game has byte-identical copies and name_evidence found no evidence for the
 * mm names. Grezzo's
 * ObjSwitch_CrystalSwitchOff and ObjSwitch_CrystalSwitchOn fade the color's red byte by 16 a frame (up to 255 or
 * down to 0) and set it to its end value wherever they start a turn; their disable timer is 15. They do not match yet
 * (NON_MATCHING).
 * ObjSwitch_DrawCrystalSwitch: MM3D draws the model at 0x318 with a copy of actor.modelMtx (0x333148), after
 * FUN_0059c0d4 on the actor's material (0x333168, where mm calls func_800B8118); color.r / 255.0f is the alpha of the
 * model's constant color 4 (0x333198, where mm sets the primitive color), and there is no AnimatedMat call.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * FUN_0046758c is mm's ObjSwitch_Draw. mm's drawFunc table is read from the game's data at 0x68C5C8
 * (sObjSwitchDrawFuncs, 0x467598). */
#include "game/actors/Obj_Switch/z_obj_switch.h"

extern "C" {

static void ObjSwitch_SetFloorSwitchSnapPlayerState(ObjSwitch* self, s32 state) {
    if (FUN_004ec7dc(&self->dyna)) {
        self->floorSwitchPlayerSnapState = state;
    }
}

static void ObjSwitch_TryPlayCutsceneInit(ObjSwitch* self, PlayState* play, ObjSwitchSetupActionFunc actionFunc,
                                          s32 nextSwitchFlagState) {
    self->setupFunc = actionFunc;
    self->nextSwitchFlagState = nextSwitchFlagState;
    self->actionFunc = ObjSwitch_TryPlayCutscene;
}

void ObjSwitch_LargeFloorSwitchPushDownInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_LargeFloorSwitchPushDown;
}

void ObjSwitch_LargeFloorSwitchUp(ObjSwitch* self, PlayState* play) {
    s32 subType = OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor);

    if (subType == OBJSWITCH_SUBTYPE_ONCE) {
        if (DynaPolyActor_IsHeavySwitchPressed(&self->dyna)) {
            ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
            ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_LargeFloorSwitchPushDownInit, true);
        }
    } else if (subType == OBJSWITCH_SUBTYPE_RESET) {
        if (DynaPolyActor_IsHeavySwitchPressed(&self->dyna)) {
            ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
            ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_LargeFloorSwitchPushDownInit, true);
        }
    } else if (subType == OBJSWITCH_SUBTYPE_RESET_INVERTED && DynaPolyActor_IsHeavySwitchPressed(&self->dyna)) {
        ObjSwitch_SetFloorSwitchSnapPlayerState(self, 2);
        ObjSwitch_SetSwitchFlagState(self, play, false);
        ObjSwitch_LargeFloorSwitchPushDownInit(self);
    }
}

void ObjSwitch_TryPlayCutscene(ObjSwitch* self, PlayState* play) {
    if (gCommonData.save.health != 0) {
        if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
            ObjSwitch_SetSwitchFlagState(self, play, self->nextSwitchFlagState);
            if (self->floorSwitchPlayerSnapState == 1) {
                self->floorSwitchPlayerSnapState = 2;
            }
            self->isPlayingCutscene = true;
            self->setupFunc(self);
        } else {
            CutsceneManager_Queue(self->dyna.actor.csId, 1);
        }
    }
}

void ObjSwitch_FloorSwitchPushDownInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_FloorSwitchPushDown;
}

void ObjSwitch_FloorSwitchUp(ObjSwitch* self, PlayState* play) {
    s32 pad;

    if (OBJ_SWITCH_GET_TYPE(&self->dyna.actor) == OBJSWITCH_TYPE_FLOOR_RUSTY) {
        if (self->colliderTris.base.acFlags & AC_HIT) {
            self->colliderTris.base.acFlags &= ~AC_HIT;
            ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_FloorSwitchPushDownInit, true);
        } else {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->colliderTris.base);
        }
    } else {
        switch (OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor)) {
            case OBJSWITCH_SUBTYPE_ONCE:
                if (DynaPolyActor_IsSwitchPressed(&self->dyna) && (gCommonData.save.health != 0)) {
                    ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
                    ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_FloorSwitchPushDownInit, true);
                }
                break;

            case OBJSWITCH_SUBTYPE_SYNC:
                if (DynaPolyActor_IsSwitchPressed(&self->dyna) && (gCommonData.save.health != 0)) {
                    ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
                    ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_FloorSwitchPushDownInit, true);
                } else if (Flags_GetSwitch(play, OBJ_SWITCH_GET_SWITCH_FLAG(&self->dyna.actor))) {
                    ObjSwitch_FloorSwitchPushDownInit(self);
                }
                break;

            case OBJSWITCH_SUBTYPE_TOGGLE:
                if (DynaPolyActor_IsSwitchPressed(&self->dyna) && (gCommonData.save.health != 0)) {
                    s32 isSwitchFlagNotSet =
                        Flags_GetSwitch(play, OBJ_SWITCH_GET_SWITCH_FLAG(&self->dyna.actor)) ? false : true;

                    ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
                    ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_FloorSwitchPushDownInit, isSwitchFlagNotSet);
                }
                break;

            case OBJSWITCH_SUBTYPE_RESET:
                if (DynaPolyActor_IsSwitchPressed(&self->dyna) && (gCommonData.save.health != 0)) {
                    ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
                    ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_FloorSwitchPushDownInit, true);
                }
                break;

            case OBJSWITCH_SUBTYPE_RESET_INVERTED:
                if (DynaPolyActor_IsSwitchPressed(&self->dyna) && (gCommonData.save.health != 0)) {
                    ObjSwitch_SetFloorSwitchSnapPlayerState(self, 2);
                    ObjSwitch_SetSwitchFlagState(self, play, false);
                    ObjSwitch_FloorSwitchPushDownInit(self);
                }
                break;
        }
    }
}

void ObjSwitch_FloorSwitchRiseUpInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_FloorSwitchRiseUp;
}

void ObjSwitch_FloorSwitchDown(ObjSwitch* self, PlayState* play) {
    s32 pad;
    u32 subType = OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor);

    if (self->unk_322) {
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    }

    switch (subType) {
        case OBJSWITCH_SUBTYPE_ONCE:
        case OBJSWITCH_SUBTYPE_SYNC:
            if (!Flags_GetSwitch(play, OBJ_SWITCH_GET_SWITCH_FLAG(&self->dyna.actor))) {
                if ((play->sceneNum == SCENE_SECOM) && DynaPolyActor_IsSwitchPressed(&self->dyna)) {
                    ObjSwitch_SetSwitchFlagState(self, play, true);
                } else {
                    ObjSwitch_FloorSwitchRiseUpInit(self);
                }
            }
            break;

        case OBJSWITCH_SUBTYPE_TOGGLE:
        case OBJSWITCH_SUBTYPE_RESET:
        case OBJSWITCH_SUBTYPE_RESET_INVERTED:
            if (!DynaPolyActor_IsSwitchPressed(&self->dyna) &&
                (!Player_InCsMode(play) || (play->sceneNum == SCENE_SECOM))) {
                if (self->floorSwitchReleaseTimer <= 0) {
                    if (subType == OBJSWITCH_SUBTYPE_RESET) {
                        ObjSwitch_SetSwitchFlagState(self, play, false);
                        ObjSwitch_FloorSwitchRiseUpInit(self);
                    } else if (subType == OBJSWITCH_SUBTYPE_RESET_INVERTED) {
                        ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_FloorSwitchRiseUpInit, true);
                    } else {
                        ObjSwitch_FloorSwitchRiseUpInit(self);
                    }
                }
            } else {
                self->floorSwitchReleaseTimer = (play->sceneNum == SCENE_SECOM) ? 3 : 9;
            }
            break;
    }
}

static void ObjSwitch_CrystalUpdateTimer(ObjSwitch* self) {
    self->crystalAnimTimer++;
}

static void ObjSwitch_StopCutscene(Actor* thisx) {
    ObjSwitch* self = (ObjSwitch*)thisx;

    if (self->isPlayingCutscene) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        self->isPlayingCutscene = false;
    }
}

static void ObjSwitch_PlayFootSwitchSfx(ObjSwitch* self) {
    if (self->sfxTimer <= 0) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_FOOT_SWITCH);
    }
}

static void ObjSwitch_PlayDiamondSwitchSfx(ObjSwitch* self) {
    if (self->sfxTimer <= 0) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_DIAMOND_SWITCH);
    }
}

void ObjSwitch_FloorSwitchUpInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_FloorSwitchUp;
    CopyF32(&self->dyna.actor.scale.y, &self->floorSwitchUpScale);
}

static void ObjSwitch_FloorSwitchDownInit(ObjSwitch* self) {
    CopyF32(&self->dyna.actor.scale.y, &self->floorSwitchDownScale);
    self->floorSwitchReleaseTimer = 9;
    self->actionFunc = ObjSwitch_FloorSwitchDown;
}

void ObjSwitch_FloorSwitchPushDown(ObjSwitch* self, PlayState* play) {
    self->dyna.actor.scale.y -= 0.0495f;
    if (self->dyna.actor.scale.y <= self->floorSwitchDownScale) {
        ObjSwitch_PlayFootSwitchSfx(self);
        ObjSwitch_StopCutscene(&self->dyna.actor);
        ObjSwitch_FloorSwitchDownInit(self);
    }
}

void ObjSwitch_EyeSwitchOpenInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_EyeSwitchOpen;
    self->eyeTexIndex = 0;
}

static void ObjSwitch_EyeSwitchClosedInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_EyeSwitchClosed;
    self->eyeTexIndex = 3;
}

void ObjSwitch_EyeSwitchUnfrozen(ObjSwitch* self, PlayState* play) {
    if (Flags_GetSwitch(play, OBJ_SWITCH_GET_SWITCH_FLAG(&self->dyna.actor))) {
        ObjSwitch_EyeSwitchClosedInit(self);
    } else {
        ObjSwitch_EyeSwitchOpenInit(self);
    }
}

void ObjSwitch_EyeSwitchClosing(ObjSwitch* self, PlayState* play) {
    self->eyeTexIndex++;
    if (self->eyeTexIndex >= 3) {
        ObjSwitch_StopCutscene(&self->dyna.actor);
        ObjSwitch_PlayFootSwitchSfx(self);
        ObjSwitch_EyeSwitchClosedInit(self);
    }
}

void FUN_003c1634(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_EyeSwitchOpening;
}

void ObjSwitch_CrystalSwitchOffInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_CrystalSwitchOff;
}

static void ObjSwitch_CrystalSwitchOnInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_CrystalSwitchOn;
}

void ObjSwitch_CrystalSwitchTurnOn(ObjSwitch* self, PlayState* play) {
    s32 switchHit = (self->colliderJntSph.base.acFlags & AC_HIT) != 0;
    s32 subType = OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor);

    if (switchHit) {
        self->disableCrystalSwitchTimer = 15;
    }
    ObjSwitch_StopCutscene(&self->dyna.actor);
    if (subType == OBJSWITCH_SUBTYPE_TOGGLE) {
        ObjSwitch_CrystalUpdateTimer(self);
    }
    ObjSwitch_PlayDiamondSwitchSfx(self);
    ObjSwitch_CrystalSwitchOnInit(self);
}

void FUN_004b00f0(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_CrystalSwitchTurnOn;
}

void FUN_004b0100(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_CrystalSwitchTurnOff;
}

#ifdef NON_MATCHING
// 15 words off: the same code, but the game holds the color in r1 and switchHit in r2 (then the TryPlayCutscene
// pointer and true in r2 and r3); armcc swaps them. The fade as a conditional expression, or after the timer, is
// further off.
void ObjSwitch_CrystalSwitchOff(ObjSwitch* self, PlayState* play) {
    s32 switchHit = (self->colliderJntSph.base.acFlags & AC_HIT) != 0;
    s32 canActivate = switchHit && !(self->collisionFlags & AC_HIT) && (self->disableCrystalSwitchTimer <= 0);

    if (self->color.r < 255 - 16) {
        self->color.r += 16;
    } else {
        self->color.r = 255;
    }
    if (switchHit) {
        self->disableCrystalSwitchTimer = 15;
    }
    switch (OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor)) {
        case OBJSWITCH_SUBTYPE_ONCE:
            if (canActivate) {
                self->color.r = 255;
                ObjSwitch_TryPlayCutsceneInit(self, play, FUN_004b00f0, true);
            }
            break;

        case OBJSWITCH_SUBTYPE_SYNC:
            if (canActivate) {
                self->color.r = 255;
                ObjSwitch_TryPlayCutsceneInit(self, play, FUN_004b00f0, true);

            } else if (Flags_GetSwitch(play, OBJ_SWITCH_GET_SWITCH_FLAG(&self->dyna.actor))) {
                self->color.r = 255;
                self->disableCrystalSwitchTimer = 15;
                FUN_004b00f0(self);
            }
            break;

        case OBJSWITCH_SUBTYPE_TOGGLE:
            if (canActivate) {
                self->color.r = 255;
                ObjSwitch_TryPlayCutsceneInit(self, play, FUN_004b00f0, true);
            }
            ObjSwitch_CrystalUpdateTimer(self);
            break;
    }
}

// 22 words off: as ObjSwitch_CrystalSwitchOff, the game holds canActivate in r2, the color in r3 and play in ip;
// armcc holds them in r1, r2 and r3.
void ObjSwitch_CrystalSwitchOn(ObjSwitch* self, PlayState* play) {
    s32 switchHit = (self->colliderJntSph.base.acFlags & AC_HIT) != 0;
    s32 canActivate = switchHit && !(self->collisionFlags & AC_HIT) && (self->disableCrystalSwitchTimer <= 0);

    if (self->color.r > 16) {
        self->color.r -= 16;
    } else {
        self->color.r = 0;
    }
    if (switchHit) {
        self->disableCrystalSwitchTimer = 15;
    }
    switch (OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor)) {
        case OBJSWITCH_SUBTYPE_ONCE:
        case OBJSWITCH_SUBTYPE_SYNC:
            if (!Flags_GetSwitch(play, OBJ_SWITCH_GET_SWITCH_FLAG(&self->dyna.actor))) {
                self->color.r = 0;
                self->disableCrystalSwitchTimer = 15;
                FUN_004b0100(self);
            }
            break;

        case OBJSWITCH_SUBTYPE_TOGGLE:
            if (canActivate) {
                self->color.r = 0;
                ObjSwitch_TryPlayCutsceneInit(self, play, FUN_004b0100, false);
            }
            break;
    }
    ObjSwitch_CrystalUpdateTimer(self);
}
#endif

void ObjSwitch_LargeFloorSwitchUpInit(ObjSwitch* self) {
    self->dyna.actor.scale.y = 0.2475f;
    self->actionFunc = ObjSwitch_LargeFloorSwitchUp;
}

static void ObjSwitch_LargeFloorSwitchDownInit(ObjSwitch* self) {
    self->dyna.actor.scale.y = 33.0f / 2000.0f;
    self->floorSwitchReleaseTimer = 9;
    self->actionFunc = ObjSwitch_LargeFloorSwitchDown;
}

void ObjSwitch_LargeFloorSwitchPushDown(ObjSwitch* self, PlayState* play) {
    self->dyna.actor.scale.y -= 0.074250005f;
    if (self->dyna.actor.scale.y <= (33.0f / 2000.0f)) {
        ObjSwitch_PlayFootSwitchSfx(self);
        ObjSwitch_StopCutscene(&self->dyna.actor);
        ObjSwitch_LargeFloorSwitchDownInit(self);
    }
}

void ObjSwitch_DrawCrystalSwitch(ObjSwitch* self, PlayState* play) {
    Mtx34 mtx(self->dyna.actor.modelMtx);

    FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->dyna.actor.unk_17C, &self->dyna.actor.world.pos, 0.0f);
    FUN_0020eac4(self->unk_318, 4, 2, 0.0f, 0.0f, 0.0f, self->color.r / 255.0f);
    if (self->unk_318 != NULL) {
        FUN_001fe898(self->unk_318, &mtx);
        FUN_0020a898(self->unk_318, 0);
    }
}

void FUN_0046758c(Actor* thisx, PlayState* play) {
    ObjSwitch* self = (ObjSwitch*)thisx;

    sObjSwitchDrawFuncs[OBJ_SWITCH_GET_TYPE(&self->dyna.actor)](self, play);
}

#ifdef NON_MATCHING
// MM3D's: tells FUN_00512adc which of the eye's two triangles was hit.
static void ObjSwitch_TakeEyeHit(ObjSwitch* self, PlayState* play, s32 arg2) {
    s32 i;

    if (self->colliderTris.base.acFlags & AC_HIT) {
        for (i = 0; i < 2; i++) {
            if (self->colliderTris.elements[i].base.acElemFlags & ACELEM_HIT) {
                break;
            }
        }
        if (i < 2) {
            self->colliderTris.base.acFlags &= ~AC_HIT;
            FUN_00512adc(play, &self->colliderTris.elements[i].base, arg2);
        }
    }
}

// 8 words off: the game keeps the actor in r5 (0x288E5C).
void ObjSwitch_EyeSwitchOpen(ObjSwitch* self, PlayState* play) {
    if (FUN_002f1afc(self) || OBJ_SWITCH_IS_FROZEN(&self->dyna.actor)) {
        ObjSwitch_TakeEyeHit(self, play, 0);
        OBJ_SWITCH_UNSET_FROZEN(&self->dyna.actor);
        ObjSwitch_TryPlayCutsceneInit(self, play, FUN_003ec8fc, true);
    }
}

// 7 words off: the order in which params and the next action are stored (0x25FE18, 0x25FE4C).
void ObjSwitch_EyeSwitchClosed(ObjSwitch* self, PlayState* play) {
    switch (OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor)) {
        case OBJSWITCH_SUBTYPE_ONCE:
            if (!Flags_GetSwitch(play, OBJ_SWITCH_GET_SWITCH_FLAG(&self->dyna.actor))) {
                OBJ_SWITCH_UNSET_FROZEN(&self->dyna.actor);
                FUN_003c1634(self);
            }
            break;

        case OBJSWITCH_SUBTYPE_TOGGLE:
            if (FUN_002f1afc(self) || OBJ_SWITCH_IS_FROZEN(&self->dyna.actor)) {
                OBJ_SWITCH_UNSET_FROZEN(&self->dyna.actor);
                ObjSwitch_TryPlayCutsceneInit(self, play, FUN_003c1634, false);
            }
            break;
    }
    ObjSwitch_TakeEyeHit(self, play, 2);
}
#endif
}
