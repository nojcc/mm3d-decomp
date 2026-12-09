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
 */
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
}
